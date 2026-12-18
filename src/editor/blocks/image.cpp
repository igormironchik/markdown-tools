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
#include <QNetworkAccessManager>
#include <QPromise>
#include <QFuture>
#include <QFutureWatcher>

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
{
}

Image::~Image() = default;

QByteArray Image::missingImage() const
{
    QFile f(QStringLiteral(":/res/img/image-missing.png"));

    if (f.open(QIODevice::ReadOnly)) {
        const auto data = f.readAll();
        f.close();
        return data;
    }

    return {};
}

struct NetRes {
    QByteArray m_data;
    bool m_isSvg = false;
};

class LoadImageFromNetwork final : public QObject
{
    Q_OBJECT

Q_SIGNALS:
    void start();

public:
    LoadImageFromNetwork(const QUrl &url, QPromise<NetRes> promise)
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

QByteArray Image::localImage(const QString &fileName, bool svg, bool zipped, bool *setIsSvg) const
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
        return missingImage();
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
        auto future = promise.future();

        auto load = new LoadImageFromNetwork(QUrl(item->url()), std::move(promise));
        load->moveToThread(workingThread());
        Q_EMIT load->start();

        return {};
    } else {
        return missingImage();
    }
}

} /* namespace MdEditor */

#include "image.moc"
