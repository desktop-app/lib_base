// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "base/debug_log.h"

#include "base/integration.h"

namespace base {

void LogWriteMain(const QString &message) {
	if (const auto instance = Integration::InstanceOrNull()) {
		instance->logMessage(message);
	}
}

void LogWriteDebug(const QString &message, const char *file, int line) {
	if (const auto instance = Integration::InstanceOrNull()) {
		instance->logMessageDebug(QString("%1 (%2 : %3)").arg(
			message,
			QString::fromUtf8(file),
			QString::number(line)));
	}
}

bool LogSkipDebug() {
	const auto instance = Integration::InstanceOrNull();
	return !instance || instance->logSkipDebug();
}

QString LogProfilePrefix() {
	const auto now = crl::profile();
	return '[' + QString::number(now / 1000., 'f', 3) + "] ";
}

} // namespace base
