/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XGameStreaming
 *
 * C++ port of the C xgameruntime (Xodus fork). Generated with tools/module_from_idl.py:
 * the methods are stubs that return the same values as the C version. Strive does not use this module.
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

#include <atomic>

class XGameStreamingImpl :
    public IXGameStreamingImpl3
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXGameStreamingImpl ) ||
             iid == __uuidof( IXGameStreamingImpl2 ) ||
             iid == __uuidof( IXGameStreamingImpl3 ) )
        {
            AddRef();
            *out = static_cast<IXGameStreamingImpl3 *>(this);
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

    // ------------------------------------------------------------ IXGameStreamingImpl

    HRESULT WINAPI XGameStreamingInitialize(  ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    void WINAPI XGameStreamingUninitialize(  ) override
    {
        FIXME( "stub!\n" );
    }

    BOOLEAN WINAPI XGameStreamingIsStreaming(  ) override
    {
        FIXME( "stub!\n" );
        return FALSE;
    }

    HRESULT WINAPI XGameStreamingRegisterClientPropertiesChanged( XGameStreamingClientId client, XTaskQueueHandle queue, void *context, XGameStreamingClientPropertiesChangedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        FIXME( "queue %p, context %p, callback %p, token %p stub!\n", queue, context, callback, token );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XGameStreamingUnregisterClientPropertiesChanged( XGameStreamingClientId client, XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        FIXME( "stub!\n" );
        return FALSE;
    }

    HRESULT WINAPI XGameStreamingGetStreamPhysicalDimensions( XGameStreamingClientId client, UINT32 *horizontalMm, UINT32 *verticalMm ) override
    {
        FIXME( "horizontalMm %p, verticalMm %p stub!\n", horizontalMm, verticalMm );
        return E_NOTIMPL;
    }

    UINT32 WINAPI XGameStreamingGetClientCount(  ) override
    {
        FIXME( "stub!\n" );
        return 0;
    }

    HRESULT WINAPI XGameStreamingGetClients( UINT32 clientCount, XGameStreamingClientId *clients, UINT32 *clientsUsed ) override
    {
        FIXME( "clients %p, clientsUsed %p stub!\n", clients, clientsUsed );
        return E_NOTIMPL;
    }

    XGameStreamingConnectionState WINAPI XGameStreamingGetConnectionState( XGameStreamingClientId client ) override
    {
        FIXME( "stub!\n" );
        return XGameStreamingConnectionState::Disconnected;
    }

    HRESULT WINAPI XGameStreamingRegisterConnectionStateChanged( XTaskQueueHandle queue, void *context, XGameStreamingConnectionStateChangedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        FIXME( "queue %p, context %p, callback %p, token %p stub!\n", queue, context, callback, token );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XGameStreamingUnregisterConnectionStateChanged( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        FIXME( "stub!\n" );
        return FALSE;
    }

    HRESULT WINAPI XGameStreamingGetStreamAddedLatency( XGameStreamingClientId client, UINT32 *averageInputLatencyUs, UINT32 *averageOutputLatencyUs, UINT32 *standardDeviationUs ) override
    {
        FIXME( "averageInputLatencyUs %p, averageOutputLatencyUs %p, standardDeviationUs %p stub!\n", averageInputLatencyUs, averageOutputLatencyUs, standardDeviationUs );
        return E_NOTIMPL;
    }

    SIZE_T WINAPI XGameStreamingGetServerLocationNameSize(  ) override
    {
        FIXME( "stub!\n" );
        return 0;
    }

    HRESULT WINAPI XGameStreamingGetServerLocationName( SIZE_T serverLocationNameSize, char *serverLocationName ) override
    {
        FIXME( "serverLocationName %p stub!\n", serverLocationName );
        return E_NOTIMPL;
    }

    void WINAPI XGameStreamingHideTouchControls(  ) override
    {
        FIXME( "stub!\n" );
    }

    void WINAPI XGameStreamingShowTouchControlLayout( const char *layout ) override
    {
        FIXME( "layout %p stub!\n", layout );
    }

    void WINAPI XGameStreamingHideTouchControlsOnClient( XGameStreamingClientId client ) override
    {
        FIXME( "stub!\n" );
    }

    void WINAPI XGameStreamingShowTouchControlLayoutOnClient( XGameStreamingClientId client, const char *layout ) override
    {
        FIXME( "layout %p stub!\n", layout );
    }

    HRESULT WINAPI XGameStreamingIsTouchInputEnabled( XGameStreamingClientId client, BOOLEAN *touchInputEnabled ) override
    {
        FIXME( "touchInputEnabled %p stub!\n", touchInputEnabled );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingGetLastFrameDisplayed( XGameStreamingClientId client, D3D12XBOX_FRAME_PIPELINE_TOKEN *framePipelineToken ) override
    {
        FIXME( "framePipelineToken %p stub!\n", framePipelineToken );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingGetAssociatedFrame( IGameInputReading *gamepadReading, D3D12XBOX_FRAME_PIPELINE_TOKEN *framePipelineToken ) override
    {
        FIXME( "gamepadReading %p, framePipelineToken %p stub!\n", gamepadReading, framePipelineToken );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingGetGamepadPhysicality( IGameInputReading *gamepadReading, XGameStreamingGamepadPhysicality *gamepadPhysicality ) override
    {
        FIXME( "gamepadReading %p, gamepadPhysicality %p stub!\n", gamepadReading, gamepadPhysicality );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingUpdateTouchControlsState( SIZE_T operationCount, const XGameStreamingTouchControlsStateOperation *operations ) override
    {
        FIXME( "operations %p stub!\n", operations );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingUpdateTouchControlsStateOnClient( XGameStreamingClientId client, SIZE_T operationCount, const XGameStreamingTouchControlsStateOperation *operations ) override
    {
        FIXME( "operations %p stub!\n", operations );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingShowTouchControlsWithStateUpdate( const char *layout, SIZE_T operationCount, const XGameStreamingTouchControlsStateOperation *operations ) override
    {
        FIXME( "layout %p, operations %p stub!\n", layout, operations );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingShowTouchControlsWithStateUpdateOnClient( XGameStreamingClientId client, const char *layout, SIZE_T operationCount, const XGameStreamingTouchControlsStateOperation *operations ) override
    {
        FIXME( "layout %p, operations %p stub!\n", layout, operations );
        return E_NOTIMPL;
    }

    SIZE_T WINAPI XGameStreamingGetTouchBundleVersionNameSize( XGameStreamingClientId client ) override
    {
        FIXME( "stub!\n" );
        return 0;
    }

    HRESULT WINAPI XGameStreamingGetTouchBundleVersion( XGameStreamingClientId client, XVersion *version, SIZE_T versionNameSize, char *versionName ) override
    {
        FIXME( "version %p, versionName %p stub!\n", version, versionName );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingGetClientIPAddress( XGameStreamingClientId client, SIZE_T ipAddressSize, char *ipAddress ) override
    {
        FIXME( "ipAddress %p stub!\n", ipAddress );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXGameStreamingImpl2

    HRESULT WINAPI XGameStreamingGetSessionId( XGameStreamingClientId client, SIZE_T sessionIdSize, char *sessionId, SIZE_T *sessionIdUsed ) override
    {
        FIXME( "sessionId %p, sessionIdUsed %p stub!\n", sessionId, sessionIdUsed );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXGameStreamingImpl3

    HRESULT WINAPI XGameStreamingGetDisplayDetails( XGameStreamingClientId client, UINT32 maxSupportedPixels, float widestSupportedAspectRatio, float tallestSupportedAspectRatio, XGameStreamingDisplayDetails *displayDetails ) override
    {
        FIXME( "displayDetails %p stub!\n", displayDetails );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XGameStreamingSetResolution( UINT32 width, UINT32 height ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

private:
    std::atomic_long ref{ 1 };
};

static XGameStreamingImpl g_x_game_streaming;

IXGameStreamingImpl3 *x_game_streaming_impl = static_cast<IXGameStreamingImpl3 *>(&g_x_game_streaming);
