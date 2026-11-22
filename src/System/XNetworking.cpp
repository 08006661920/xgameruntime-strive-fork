/*
 * Xbox Game runtime Library
 *  GDK Component: Networking API -> XNetworking
 *
 * C++ port of the C xgameruntime (Xodus fork), tested with Guilty Gear -Strive-.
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
#include "AsyncResult.h"

#include <atomic>
#include <cstdlib>
#include <new>

static constexpr UINT16 PreferredUdpPort = 3074;

// XCurl asks for the TLS security info on every request. Windows answers OK to everything; here: TLS 1.2/1.3 and
// no thumbprints (no extra pinning). The actual certificate validation is done by the TLS stack below.
static constexpr UINT32 TlsFlags = 0x00000800 /* TLS1_2 */ | 0x00002000 /* TLS1_3 */;

static const char SecurityInfoIdentity[] = "XNetworkingQuerySecurityInformationForUrl";
static const char PortIdentity[] = "XNetworkingQueryPreferredLocalUdpMultiplayerPortAsync";

static HRESULT GetConnectivityHint( XNetworkingConnectivityHint *hint )
{
    if (!hint) return E_POINTER;

    // XODUS_OFFLINE=1 simulates "no network"
    const char *off = getenv( "XODUS_OFFLINE" );
    *hint = {};
    hint->connectivityLevel = (off && atoi( off )) ? XNetworkingConnectivityLevelHint::None
                                                   : XNetworkingConnectivityLevelHint::InternetAccess;
    hint->connectivityCost = XNetworkingConnectivityCostHint::Unrestricted;
    hint->ianaInterfaceType = 6; // ethernet
    hint->networkInitialized = TRUE;
    return S_OK;
}

// Initial network status notification on registration: some games only learn it through this callback.
struct HintNotify
{
    XNetworkingConnectivityHintChangedCallback *callback;
    void *context;
};

static void __stdcall HintNotifyCallback( void *context, BOOLEAN canceled )
{
    auto *n = static_cast<HintNotify *>(context);
    XNetworkingConnectivityHint hint;
    if (!canceled && SUCCEEDED( GetConnectivityHint( &hint ) ))
    {
        TRACE( "connectivity notification to %p(%p): level %u.\n", n->callback, n->context, static_cast<UINT32>(hint.connectivityLevel) );
        n->callback( n->context, &hint );
    }
    delete n;
}

class XNetworkingImpl :
    public IXNetworkingImpl2
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXNetworkingImpl ) ||
             iid == __uuidof( IXNetworkingImpl2 ) )
        {
            AddRef();
            *out = static_cast<IXNetworkingImpl2 *>(this);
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
        // Polymorphic classes should not be deleted.
        return curr;
    }

    HRESULT WINAPI XNetworkingQueryPreferredLocalUdpMultiplayerPort( UINT16 *preferredLocalUdpMultiplayerPort ) override
    {
        TRACE( "port %p.\n", preferredLocalUdpMultiplayerPort );
        if (!preferredLocalUdpMultiplayerPort) return E_POINTER;
        *preferredLocalUdpMultiplayerPort = PreferredUdpPort;
        return S_OK;
    }

    HRESULT WINAPI XNetworkingQueryPreferredLocalUdpMultiplayerPortAsync( XAsyncBlock *asyncBlock ) override
    {
        TRACE( "asyncBlock %p.\n", asyncBlock );
        return AsyncBeginWithValue( asyncBlock, PortIdentity, PortIdentity, PreferredUdpPort );
    }

    HRESULT WINAPI XNetworkingQueryPreferredLocalUdpMultiplayerPortAsyncResult( XAsyncBlock *asyncBlock, UINT16 *preferredLocalUdpMultiplayerPort ) override
    {
        TRACE( "asyncBlock %p.\n", asyncBlock );
        if (!preferredLocalUdpMultiplayerPort) return E_POINTER;
        return ::XAsyncGetResult( asyncBlock, PortIdentity, sizeof(UINT16), preferredLocalUdpMultiplayerPort, nullptr );
    }

    HRESULT WINAPI XNetworkingRegisterPreferredLocalUdpMultiplayerPortChanged( XTaskQueueHandle queue, void *context, XNetworkingPreferredLocalUdpMultiplayerPortChangedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        FIXME( "queue %p, context %p, callback %p, token %p stub!\n", queue, context, callback, token );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XNetworkingUnregisterPreferredLocalUdpMultiplayerPortChanged( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        FIXME( "token %llu, wait %d stub!\n", static_cast<unsigned long long>(token.token), wait );
        return FALSE;
    }

    HRESULT WINAPI XNetworkingQuerySecurityInformationForUrlAsync( const char *url, XAsyncBlock *asyncBlock ) override
    {
        TRACE( "url %s, asyncBlock %p.\n", url ? url : "(null)", asyncBlock );
        if (!url) return E_INVALIDARG;
        return BeginSecurityInfo( asyncBlock );
    }

    HRESULT WINAPI XNetworkingQuerySecurityInformationForUrlAsyncResultSize( XAsyncBlock *asyncBlock, SIZE_T *securityInformationBufferByteCount ) override
    {
        TRACE( "asyncBlock %p, size %p.\n", asyncBlock, securityInformationBufferByteCount );
        if (!securityInformationBufferByteCount) return E_POINTER;
        return ::XAsyncGetResultSize( asyncBlock, securityInformationBufferByteCount );
    }

    HRESULT WINAPI XNetworkingQuerySecurityInformationForUrlAsyncResult( XAsyncBlock *asyncBlock, SIZE_T securityInformationBufferByteCount, SIZE_T *securityInformationBufferByteCountUsed, UINT8 *securityInformationBuffer, XNetworkingSecurityInformation **securityInformation ) override
    {
        TRACE( "asyncBlock %p, size %Iu.\n", asyncBlock, securityInformationBufferByteCount );
        if (!securityInformationBuffer || !securityInformation) return E_POINTER;

        HRESULT hr = ::XAsyncGetResult( asyncBlock, SecurityInfoIdentity, securityInformationBufferByteCount,
                                        securityInformationBuffer, securityInformationBufferByteCountUsed );
        if (FAILED( hr )) return hr;

        *securityInformation = reinterpret_cast<XNetworkingSecurityInformation *>(securityInformationBuffer);
        (*securityInformation)->thumbprintCount = 0;
        (*securityInformation)->thumbprints = nullptr;
        return S_OK;
    }

    HRESULT WINAPI XNetworkingQuerySecurityInformationForUrlUtf16Async( const WCHAR *url, XAsyncBlock *asyncBlock ) override
    {
        TRACE( "url %p, asyncBlock %p.\n", url, asyncBlock );
        if (!url) return E_INVALIDARG;
        return BeginSecurityInfo( asyncBlock );
    }

    HRESULT WINAPI XNetworkingQuerySecurityInformationForUrlUtf16AsyncResultSize( XAsyncBlock *asyncBlock, SIZE_T *securityInformationBufferByteCount ) override
    {
        return XNetworkingQuerySecurityInformationForUrlAsyncResultSize( asyncBlock, securityInformationBufferByteCount );
    }

    HRESULT WINAPI XNetworkingQuerySecurityInformationForUrlUtf16AsyncResult( XAsyncBlock *asyncBlock, SIZE_T securityInformationBufferByteCount, SIZE_T *securityInformationBufferByteCountUsed, UINT8 *securityInformationBuffer, XNetworkingSecurityInformation **securityInformation ) override
    {
        return XNetworkingQuerySecurityInformationForUrlAsyncResult( asyncBlock, securityInformationBufferByteCount, securityInformationBufferByteCountUsed, securityInformationBuffer, securityInformation );
    }

    HRESULT WINAPI XNetworkingVerifyServerCertificate( void *requestHandle, const XNetworkingSecurityInformation *securityInformation ) override
    {
        TRACE( "requestHandle %p, securityInformation %p.\n", requestHandle, securityInformation );
        if (!requestHandle || !securityInformation) return E_INVALIDARG;
        return S_OK;
    }

    HRESULT WINAPI XNetworkingGetConnectivityHint( XNetworkingConnectivityHint *connectivityHint ) override
    {
        TRACE( "connectivityHint %p.\n", connectivityHint );
        return GetConnectivityHint( connectivityHint );
    }

    HRESULT WINAPI XNetworkingRegisterConnectivityHintChanged( XTaskQueueHandle queue, void *context, XNetworkingConnectivityHintChangedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        TRACE( "queue %p, context %p, callback %p, token %p (initial notification).\n", queue, context, callback, token );
        if (!callback || !token) return E_INVALIDARG;

        token->token = static_cast<UINT64>(++nextToken);
        if (auto *n = new (std::nothrow) HintNotify{ callback, context })
        {
            if (FAILED( QueueCompletionCallback( queue, 50, n, HintNotifyCallback ) )) delete n;
        }
        return S_OK;
    }

    BOOLEAN WINAPI XNetworkingUnregisterConnectivityHintChanged( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        TRACE( "token %llu, wait %d.\n", static_cast<unsigned long long>(token.token), wait );
        return TRUE;
    }

    HRESULT WINAPI XNetworkingQueryConfigurationSetting( XNetworkingConfigurationSetting configurationSetting, UINT64 *value ) override
    {
        FIXME( "configurationSetting %u, value %p stub!\n", static_cast<UINT32>(configurationSetting), value );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XNetworkingSetConfigurationSetting( XNetworkingConfigurationSetting configurationParameter, UINT64 value ) override
    {
        FIXME( "configurationParameter %u, value %llu stub!\n", static_cast<UINT32>(configurationParameter), static_cast<unsigned long long>(value) );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XNetworkingQueryStatistics( XNetworkingStatisticsType statisticsType, XNetworkingStatisticsBuffer *statisticsBuffer ) override
    {
        FIXME( "statisticsType %u, statisticsBuffer %p stub!\n", static_cast<UINT32>(statisticsType), statisticsBuffer );
        return E_NOTIMPL;
    }

private:
    static HRESULT BeginSecurityInfo( XAsyncBlock *asyncBlock )
    {
        XNetworkingSecurityInformation info{};
        info.enabledHttpSecurityProtocolFlags = TlsFlags;
        return AsyncBeginWithValue( asyncBlock, SecurityInfoIdentity, SecurityInfoIdentity, info );
    }

    std::atomic_long ref{ 1 };
    std::atomic_long nextToken{ 100 };
};

static XNetworkingImpl g_x_networking;

IXNetworkingImpl *x_networking_impl = static_cast<IXNetworkingImpl *>(&g_x_networking);
