/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "image.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/renderer_aux.h>

// Qt include.
#include <QFile>
#include <QFuture>
#include <QNetworkAccessManager>
#include <QPainter>
#include <QPromise>

namespace MdEditor
{

//
// Image
//

Image::Image(const Settings &s,
             MD::Image *i,
             QWidget *parent,
             MD::Link *inLink,
             QThread *thread)
    : InlineBlock(s,
                  inLink,
                  parent,
                  thread)
    , m_i(i)
    , m_watcher(new QFutureWatcher<NetRes>(this))
{
    connect(m_watcher, &QFutureWatcher<NetRes>::finished, this, &Image::loadingFinished);

    m_data.m_data = loadImage(i, &m_data.m_isSvg);

    applyImage();
}

Image::~Image() = default;

void Image::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawImage(rect().x() + (width() - m_scaled.width()) / 2, rect().y(), m_scaled);
}

void Image::applyImage()
{
    if (!m_data.m_data.isEmpty()) {
        if (m_data.m_isSvg) {
        } else {
            m_img = QImage::fromData(m_data.m_data);
            m_scaled = m_img;
        }

        updateGeometry();
    }
}

QSize Image::sizeHint() const
{
    return (m_img.isNull() ? minimumSizeHint() : m_img.size());
}

QSize Image::minimumSizeHint() const
{
    static const int s_min = 25;

    return QSize(s_min, s_min);
}

int Image::heightForWidth(int w) const
{
    if (!m_img.isNull()) {
        if (m_width != w) {
            Image *that = const_cast<Image *>(this);

            if (w < m_img.width()) {
                that->m_scaled = m_img.scaledToWidth(w, Qt::SmoothTransformation);
            } else {
                that->m_scaled = m_img;
            }

            that->m_width = w;
        }

        return m_scaled.height();
    } else {
        static const int s_minHeight = 25;

        return s_minHeight;
    }
}

void Image::loadingFinished()
{
    m_data = m_watcher->result();
}

QByteArray Image::missingImage(bool *isSvg) const
{
    if (isSvg) {
        *isSvg = false;
    }

    QFile f(QStringLiteral(":/res/img/image-missing.png"));

    if (f.open(QIODevice::ReadOnly)) {
        const auto data = f.readAll();
        f.close();
        return data;
    }

    return {};
}

class LoadImageFromNetwork final : public QObject
{
    Q_OBJECT

Q_SIGNALS:
    void start();

public:
    LoadImageFromNetwork(const QUrl &url,
                         QPromise<NetRes> promise)
        : m_url(url)
        , m_promise(std::move(promise))
    {
        connect(this, &LoadImageFromNetwork::start, this, &LoadImageFromNetwork::loadImpl, Qt::QueuedConnection);
    }

    ~LoadImageFromNetwork() override = default;

private Q_SLOTS:
    void loadImpl()
    {
        m_promise.start();
        QNetworkAccessManager *m = new QNetworkAccessManager(this);
        QNetworkRequest r(m_url);
        r.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
        m_reply = m->get(r);

        connect(m_reply, &QNetworkReply::finished, this, &LoadImageFromNetwork::loadFinished);
        connect(m_reply,
                static_cast<void (QNetworkReply::*)(QNetworkReply::NetworkError)>(&QNetworkReply::errorOccurred),
                this,
                &LoadImageFromNetwork::loadError);
    }

    void loadFinished()
    {
        auto data = m_reply->readAll();
        const auto svg = QString(data.mid(0, 4).toLower());
        bool isSvg = false;

        if (svg == QStringLiteral("<svg")
            || svg == QStringLiteral("<?xm")
            || m_reply->url().fileName().toLower().endsWith(QStringLiteral("svgz"))
            || m_reply->url().fileName().toLower().endsWith(QStringLiteral("svg.gz"))
            || m_reply->url().fileName().toLower().endsWith(QStringLiteral("svg"))) {
            if (m_reply->url().fileName().toLower().endsWith(QStringLiteral("svgz"))
                || m_reply->url().fileName().toLower().endsWith(QStringLiteral("svg.gz"))) {
                m_reply->seek(0);
                data = qt_inflateSvgzDataFrom(m_reply, true);
                isSvg = true;
            }
        }

        m_promise.addResult({data, isSvg});
        m_promise.finish();

        m_reply->deleteLater();
        deleteLater();
    }

    void loadError(QNetworkReply::NetworkError)
    {
        m_promise.addResult({{}, false});
        m_promise.finish();
        m_reply->deleteLater();
        deleteLater();
    }

private:
    Q_DISABLE_COPY(LoadImageFromNetwork)

    const QUrl m_url;
    QNetworkReply *m_reply = nullptr;
    QPromise<NetRes> m_promise;
};

QByteArray Image::localImage(const QString &fileName,
                             bool svg,
                             bool zipped,
                             bool *setIsSvg) const
{
    QFile file(fileName);
    if (file.open(QIODevice::ReadOnly)) {
        const auto data = (zipped ? qt_inflateSvgzDataFrom(&file, true) : file.readAll());
        file.close();

        if (setIsSvg) {
            *setIsSvg = svg;
        }

        return data;
    } else {
        return missingImage(setIsSvg);
    }
}

QByteArray Image::loadImage(MD::Image *item,
                            bool *isSvg) const
{
    if (QFile::exists(item->url())) {
        if (item->url().toLower().endsWith(QStringLiteral("svg"))) {
            return localImage(item->url(), true, false, isSvg);
        } else if (item->url().toLower().endsWith(QStringLiteral("svgz"))
                   || item->url().toLower().endsWith(QStringLiteral("svg.gz"))) {
            return localImage(item->url(), true, true, isSvg);
        } else {
            return localImage(item->url(), false, false, isSvg);
        }
    } else if (!QUrl(item->url()).isRelative()) {
        QPromise<NetRes> promise;
        m_watcher->setFuture(promise.future());

        auto load = new LoadImageFromNetwork(QUrl(item->url()), std::move(promise));
        load->moveToThread(workingThread());
        Q_EMIT load->start();

        return {};
    } else {
        return missingImage(isSvg);
    }
}

} /* namespace MdEditor */

#include "image.moc"
