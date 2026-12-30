// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "base/platform/base_platform_network_reachability.h"

#include "base/platform/base_platform_info.h"

namespace base::Platform {
namespace {

class NetworkReachabilityImpl : public NetworkReachability {
public:
	rpl::producer<bool> availableValue() const override {
		return rpl::single(true);
	}

};

} // namespace

std::unique_ptr<NetworkReachability> NetworkReachability::Create() {
	return !::Platform::IsWindows8OrGreater()
		? std::make_unique<NetworkReachabilityImpl>()
		: nullptr;
}

} // namespace base::Platform
