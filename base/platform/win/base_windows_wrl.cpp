// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "base/platform/win/base_windows_wrl.h"

#include "base/platform/win/base_windows_safe_library.h"
#include "base/platform/base_platform_info.h"

#define LOAD_SYMBOL(lib, name) ::base::Platform::LoadMethod(lib, #name, name)

namespace base::Platform {
namespace {

using namespace ::Platform;

HRESULT(__stdcall *RoGetActivationFactory)(
	_In_ HSTRING activatableClassId,
	_In_ REFIID iid,
	_COM_Outptr_ void ** factory);

HRESULT(__stdcall *RoActivateInstance)(
	_In_ HSTRING activatableClassId,
	_COM_Outptr_ IInspectable** instance);

HRESULT(__stdcall *RoRegisterActivationFactories)(
	_In_reads_(count) HSTRING* activatableClassIds,
	_In_reads_(count) PFNGETACTIVATIONFACTORY* activationFactoryCallbacks,
	_In_ UINT32 count,
	_Out_ RO_REGISTRATION_COOKIE* cookie);

void(__stdcall *RoRevokeActivationFactories)(
	_In_ RO_REGISTRATION_COOKIE cookie);

HRESULT(__stdcall *WindowsCreateString)(
	_In_reads_opt_(length) PCNZWCH sourceString,
	UINT32 length,
	_Outptr_result_maybenull_ _Result_nullonfailure_ HSTRING* string);

HRESULT(__stdcall *WindowsCreateStringReference)(
	_In_reads_opt_(length + 1) PCWSTR sourceString,
	UINT32 length,
	_Out_ HSTRING_HEADER * hstringHeader,
	_Outptr_result_maybenull_ _Result_nullonfailure_ HSTRING *string);

HRESULT(__stdcall *WindowsDeleteString)(
	_In_opt_ HSTRING string);

PCWSTR(__stdcall *WindowsGetStringRawBuffer)(
	_In_opt_ HSTRING string,
	_Out_opt_ UINT32* length);

BOOL(__stdcall *WindowsIsStringEmpty)(
	_In_opt_ HSTRING string);

HRESULT(__stdcall *WindowsStringHasEmbeddedNull)(
	_In_opt_ HSTRING string,
	_Out_ BOOL* hasEmbedNull);

} // namespace

bool SupportsWRL() {
	struct State {
		bool inited = false;
		bool supported = false;
	};
	static auto state = State();
	if (state.inited) {
		return state.supported;
	}
	state.inited = true;
	if (IsWindows8OrGreater()) {
		const auto combase = SafeLoadLibrary(L"combase.dll");
		state.supported = combase
			&& LOAD_SYMBOL(combase, RoGetActivationFactory)
			&& LOAD_SYMBOL(combase, RoActivateInstance)
			&& LOAD_SYMBOL(combase, RoRegisterActivationFactories)
			&& LOAD_SYMBOL(combase, RoRevokeActivationFactories)
			&& LOAD_SYMBOL(combase, WindowsCreateString)
			&& LOAD_SYMBOL(combase, WindowsCreateStringReference)
			&& LOAD_SYMBOL(combase, WindowsDeleteString)
			&& LOAD_SYMBOL(combase, WindowsGetStringRawBuffer)
			&& LOAD_SYMBOL(combase, WindowsIsStringEmpty)
			&& LOAD_SYMBOL(combase, WindowsStringHasEmbeddedNull);
	}
	return state.supported;
}

} // namespace base::Platform
