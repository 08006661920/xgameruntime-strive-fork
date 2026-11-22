/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XSystemAnalytics
 *
 * Copyright 2026 Olivia Ryan (C original), C++ port for xodus
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */
#include "../private.h"

#include <roapi.h>
#include <winstring.h>

#include <atomic>
#include <cstdlib>
#include <cstring>
#include <string>

using ABI::Windows::System::Profile::IAnalyticsInfoStatics;
using ABI::Windows::System::Profile::IAnalyticsVersionInfo;

static std::string to_utf8( HSTRING hs )
{
    UINT32 len = 0;
    const WCHAR *w = WindowsGetStringRawBuffer( hs, &len );
    int n = WideCharToMultiByte( CP_UTF8, 0, w, static_cast<int>(len), nullptr, 0, nullptr, nullptr );
    std::string s( n, '\0' );
    WideCharToMultiByte( CP_UTF8, 0, w, static_cast<int>(len), s.data(), n, nullptr, nullptr );
    return s;
}

static void copy_field( char *dst, size_t size, const std::string &src )
{
    size_t n = src.size() < size - 1 ? src.size() : size - 1;
    memcpy( dst, src.data(), n );
    dst[n] = '\0';
}

// Windows.System.Profile.AnalyticsInfo: DeviceFamily "Windows.Desktop", DeviceFamilyVersion = version packed into 64 bits
static bool analytics_info_winrt( XSystemAnalyticsInfo *info )
{
    static const WCHAR name[] = L"Windows.System.Profile.AnalyticsInfo";
    HSTRING cls = nullptr, family = nullptr, version = nullptr;
    IAnalyticsInfoStatics *statics = nullptr;
    IAnalyticsVersionInfo *vinfo = nullptr;
    bool ok = false;

    if (FAILED( WindowsCreateString( name, static_cast<UINT32>(wcslen( name )), &cls ) )) return false;
    HRESULT hr = RoGetActivationFactory( cls, __uuidof( IAnalyticsInfoStatics ), reinterpret_cast<void **>(&statics) );
    WindowsDeleteString( cls );
    if (FAILED( hr )) return false;

    if (SUCCEEDED( statics->get_VersionInfo( &vinfo ) ) &&
        SUCCEEDED( vinfo->get_DeviceFamily( &family ) ) &&
        SUCCEEDED( vinfo->get_DeviceFamilyVersion( &version ) ))
    {
        std::string fam = to_utf8( family );
        size_t dot = fam.find( '.' );
        copy_field( info->family, sizeof(info->family), fam.substr( 0, dot ) );
        copy_field( info->form, sizeof(info->form), dot == std::string::npos ? "" : fam.substr( dot + 1 ) );

        ULONGLONG v = strtoull( to_utf8( version ).c_str(), nullptr, 10 );
        info->osVersion.major = static_cast<UINT16>(v >> 48);
        info->osVersion.minor = static_cast<UINT16>((v >> 32) & 0xffff);
        info->osVersion.build = static_cast<UINT16>((v >> 16) & 0xffff);
        info->osVersion.revision = static_cast<UINT16>(v & 0xffff);
        info->hostingOsVersion = info->osVersion;
        ok = true;
    }

    if (family) WindowsDeleteString( family );
    if (version) WindowsDeleteString( version );
    if (vinfo) vinfo->Release();
    statics->Release();
    return ok;
}

class XSystemAnalyticsImpl :
    public IXSystemAnalyticsImpl
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXSystemAnalyticsImpl ) )
        {
            AddRef();
            *out = static_cast<IXSystemAnalyticsImpl *>(this);
            return S_OK;
        }

        FIXME( "%s not implemented, returning E_NOINTERFACE.\n", debugstr_guid( &iid ) );
        return E_NOINTERFACE;
    }

    ULONG WINAPI AddRef() noexcept override
    {
        ULONG curr = static_cast<ULONG>(++ref);
        TRACE( "iface %p increasing refcount to %lu.\n", this, curr );
        return curr;
    }

    ULONG WINAPI Release() noexcept override
    {
        ULONG curr = static_cast<ULONG>(--ref);
        TRACE( "iface %p decreasing refcount to %lu.\n", this, curr );
        return curr;
    }

    XSystemAnalyticsInfo * WINAPI XSystemGetAnalyticsInfo( XSystemAnalyticsInfo *ret ) override
    {
        TRACE( "ret %p.\n", ret );
        memset( ret, 0, sizeof(*ret) );
        if (analytics_info_winrt( ret )) return ret;

        // WinRT can fail if there is no COM apartment yet (xgameruntime#23). Never return NULL:
        // the game dereferences the result.
        FIXME( "WinRT AnalyticsInfo not available, using GetVersionExW.\n" );
        OSVERSIONINFOW v = { sizeof(v) };
        GetVersionExW( &v );
        ret->osVersion.major = static_cast<UINT16>(v.dwMajorVersion);
        ret->osVersion.minor = static_cast<UINT16>(v.dwMinorVersion);
        ret->osVersion.build = static_cast<UINT16>(v.dwBuildNumber);
        ret->hostingOsVersion = ret->osVersion;
        strcpy( ret->family, "Windows" );
        strcpy( ret->form, "Desktop" );
        return ret;
    }

private:
    std::atomic_long ref{ 1 };
};

static XSystemAnalyticsImpl g_x_system_analytics;

IXSystemAnalyticsImpl *x_system_analytics_impl = static_cast<IXSystemAnalyticsImpl *>(&g_x_system_analytics);
