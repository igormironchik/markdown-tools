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
#include <QResizeEvent>

// Skia includes.
#include "include/core/SkCanvas.h"
#include "include/core/SkData.h"
#include "include/core/SkStream.h"
#include "include/core/SkSurface.h"
#include "modules/svg/include/SkSVGDOM.h"
#include "modules/svg/include/SkSVGNode.h"
#include "modules/svg/include/SkSVGRenderContext.h"

// Qt include.
#include <QDir>
#include <QFileInfo>

// C++ include.
#include <limits>

namespace MdEditor
{

QImage renderSvgWithSkia(const QByteArray &svgData,
                         const QSize &targetSize = QSize())
{
    if (svgData.isEmpty()) {
        return QImage();
    }

    auto skData = SkData::MakeWithoutCopy(svgData.constData(), svgData.size());
    SkMemoryStream stream(skData);

    sk_sp<SkSVGDOM> svgDom = SkSVGDOM::Builder().make(stream);
    if (!svgDom) {
        return QImage();
    }

    QSize finalSize = targetSize;
    if (!finalSize.isValid() || finalSize.isEmpty()) {
        SkSize containerSize = svgDom->containerSize();
        if (!containerSize.isEmpty()) {
            finalSize = QSize(static_cast<int>(containerSize.width()), static_cast<int>(containerSize.height()));
        } else {
            finalSize = QSize(256, 256);
        }
    }

    QImage image(finalSize, QImage::Format_RGBA8888_Premultiplied);
    image.fill(Qt::transparent);

    SkImageInfo imageInfo =
        SkImageInfo::Make(image.width(), image.height(), kRGBA_8888_SkColorType, kPremul_SkAlphaType);

    sk_sp<SkSurface> surface = SkSurfaces::WrapPixels(imageInfo, image.bits(), image.bytesPerLine());

    if (!surface) {
        return QImage();
    }

    SkSize svgSize = svgDom->containerSize();
    if (svgSize.isEmpty() && svgDom->getRoot()) {
        const auto &root = svgDom->getRoot();
        if (root->getViewBox()) {
            svgSize = SkSize::Make(root->getViewBox()->width(), root->getViewBox()->height());
        } else {
            SkSVGLengthContext lctx(SkSize::Make(finalSize.width(), finalSize.height()));
            svgSize = root->intrinsicSize(lctx);
        }
    }

    if (!svgSize.isEmpty()) {
        float scaleX = static_cast<float>(finalSize.width()) / svgSize.width();
        float scaleY = static_cast<float>(finalSize.height()) / svgSize.height();

        surface->getCanvas()->scale(scaleX, scaleY);
    }

    svgDom->setContainerSize(SkSize::Make(finalSize.width(), finalSize.height()));
    svgDom->render(surface->getCanvas());

    return image;
}

//
// Image
//

Image::Image(const Settings &s,
             MD::Image *i,
             QWidget *parent,
             MD::Link *inLink,
             QThread *thread,
             const EditorStuff &editor)
    : InlineBlock(s,
                  inLink,
                  parent,
                  thread,
                  editor)
    , m_i(i)
    , m_watcher(new QFutureWatcher<NetRes>(this))
    , m_wd(m_i ? QFileInfo(m_i->url()).absoluteFilePath() : QString())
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

void Image::resizeEvent(QResizeEvent *e)
{
    if (!m_img.isNull()) {
        if (width() < m_img.width()) {
            if (!m_data.m_isSvg) {
                m_scaled = m_img.scaledToWidth(width(), Qt::SmoothTransformation);
            } else {
                m_scaled = renderSvgWithSkia(
                    m_data.m_data,
                    m_img.size().scaled(width(), std::numeric_limits<int>::max(), Qt::KeepAspectRatio));
            }
        } else {
            m_scaled = m_img;
        }

        update();
    }

    e->accept();
    ;
}

void Image::applyImage()
{
    if (!m_data.m_data.isEmpty()) {
        if (m_data.m_isSvg) {
            m_img = renderSvgWithSkia(m_data.m_data);
        } else {
            m_img = QImage::fromData(m_data.m_data);
        }

        m_scaled = m_img;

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
        if (w < m_img.width()) {
            const qreal f = (qreal)w / (qreal)m_img.width();
            return qRound((qreal)m_img.height() * f);
        } else {
            return m_img.height();
        }
    } else {
        static const int s_minHeight = 25;

        return s_minHeight;
    }
}

void Image::updateWorkingDir(const QString &wd)
{
    m_wd = wd;

    m_data.m_data = loadImage(m_i, &m_data.m_isSvg);

    applyImage();
}

void Image::loadingFinished()
{
    m_data = m_watcher->result();

    applyImage();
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
    if (item) {
        if (QFile::exists(m_wd + QDir::separator() + QFileInfo(item->url()).fileName())) {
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
        }
    }

    return missingImage(isSvg);
}

} /* namespace MdEditor */

#include "image.moc"
