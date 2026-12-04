// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "base/platform/linux/base_linux_xdg_activation_token.h"

#include "base/invoke_queued.h"

#include <QtGui/QGuiApplication>
#include <QtGui/QWindow>

#ifndef DESKTOP_APP_DISABLE_PRIVATE_QT_API
#include <qpa/qplatformwindow_p.h>
#elif __has_include(<KWaylandExtras>) // !DESKTOP_APP_DISABLE_PRIVATE_QT_API
#include <KWaylandExtras>
#endif // DESKTOP_APP_DISABLE_PRIVATE_QT_API && __has_include(<KWaylandExtras>)

namespace base::Platform {

void RunWithXdgActivationToken(Fn<void(QString)> callback) {
	const auto window = QGuiApplication::focusWindow();
	if (!window) {
		callback({});
		return;
	} else if (!window->isVisible()) {
		InvokeQueued(qApp, [=] {
			RunWithXdgActivationToken(callback);
		});
		return;
	}

#if !defined DESKTOP_APP_DISABLE_PRIVATE_QT_API && defined QT_FEATURE_wayland && QT_CONFIG(wayland)
	using namespace QNativeInterface;
	using namespace QNativeInterface::Private;
	const auto native = qApp->nativeInterface<QWaylandApplication>();
	const auto nativeWindow = window->nativeInterface<QWaylandWindow>();
	if (!native || !nativeWindow) {
		callback({});
		return;
	}

	QObject::connect(
		nativeWindow,
		&QWaylandWindow::xdgActivationTokenCreated,
		nativeWindow,
		callback,
		Qt::SingleShotConnection);

	nativeWindow->requestXdgActivationToken(native->lastInputSerial());
#elif __has_include(<KWaylandExtras>) // !DESKTOP_APP_DISABLE_PRIVATE_QT_API && wayland
	KWaylandExtras::xdgActivationToken(
		window,
		QString()
	).then(qApp, [=](const QString &token) {
		callback(token);
	}).onCanceled(qApp, [=] {
		callback({});
	});
#else // (DESKTOP_APP_DISABLE_PRIVATE_QT_API || !wayland) && __has_include(<KWaylandExtras>)
	callback({});
#endif // (DESKTOP_APP_DISABLE_PRIVATE_QT_API || !wayland) && !__has_include(<KWaylandExtras>)
}

QString XdgActivationToken() {
	QString result;
	QEventLoop loop;
	InvokeQueued(&loop, [&] {
		RunWithXdgActivationToken(crl::guard(&loop, [&](QString token) {
			result = token;
			loop.quit();
		}));
	});
	loop.exec();
	return result;
}

} // namespace base::Platform
