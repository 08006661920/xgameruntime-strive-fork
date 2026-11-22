/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XAppCapture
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

class XAppCaptureImpl :
    public IXAppCaptureImpl4
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXAppCaptureImpl ) ||
             iid == __uuidof( IXAppCaptureImpl2 ) ||
             iid == __uuidof( IXAppCaptureImpl3 ) ||
             iid == __uuidof( IXAppCaptureImpl4 ) )
        {
            AddRef();
            *out = static_cast<IXAppCaptureImpl4 *>(this);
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

    // ------------------------------------------------------------ IXAppCaptureImpl

    HRESULT WINAPI XAppCaptureTakeDiagnosticScreenshot( BOOLEAN gamescreenOnly, XAppCaptureScreenshotFormatFlag captureFlags, const char *filenamePrefix, XAppCaptureDiagnosticScreenshotResult *result ) override
    {
        FIXME( "filenamePrefix %p, result %p stub!\n", filenamePrefix, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureRecordDiagnosticClip( time_t startTime, UINT32 durationInMs, const char *filenamePrefix, XAppCaptureRecordClipResult *result ) override
    {
        FIXME( "filenamePrefix %p, result %p stub!\n", filenamePrefix, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureTakeScreenshot( XUserHandle requestingUser, XAppCaptureTakeScreenshotResult *result ) override
    {
        FIXME( "requestingUser %p, result %p stub!\n", requestingUser, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureOpenScreenshotStream( const char *localId, XAppCaptureScreenshotFormatFlag screenshotFormat, XAppCaptureScreenshotStreamHandle *handle, UINT64 *totalBytes ) override
    {
        FIXME( "localId %p, handle %p, totalBytes %p stub!\n", localId, handle, totalBytes );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureReadScreenshotStream( XAppCaptureScreenshotStreamHandle handle, UINT64 startPosition, UINT32 bytesToRead, UINT8 *buffer, UINT32 *bytesWritten ) override
    {
        FIXME( "handle %p, buffer %p, bytesWritten %p stub!\n", handle, buffer, bytesWritten );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureCloseScreenshotStream( XAppCaptureScreenshotStreamHandle handle ) override
    {
        FIXME( "handle %p stub!\n", handle );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureEnableRecord(  ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureDisableRecord(  ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXAppCaptureImpl2

    HRESULT WINAPI XAppCaptureGetVideoCaptureSettings( XAppCaptureVideoCaptureSettings *userCaptureSettings ) override
    {
        FIXME( "userCaptureSettings %p stub!\n", userCaptureSettings );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureRecordTimespan( const SYSTEMTIME *startTimestamp, UINT64 durationInMilliseconds, XAppCaptureLocalResult *result ) override
    {
        FIXME( "startTimestamp %p, result %p stub!\n", startTimestamp, result );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureReadLocalStream( XAppCaptureLocalStreamHandle handle, SIZE_T startPosition, UINT32 bytesToRead, UINT8 *buffer, UINT32 *bytesWritten ) override
    {
        FIXME( "handle %p, buffer %p, bytesWritten %p stub!\n", handle, buffer, bytesWritten );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureCloseLocalStream( XAppCaptureLocalStreamHandle handle ) override
    {
        FIXME( "handle %p stub!\n", handle );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXAppCaptureImpl3

    HRESULT WINAPI XAppCaptureStartUserRecord( XUserHandle requestingUser, UINT32 localIdBufferLength, char *localIdBuffer ) override
    {
        FIXME( "requestingUser %p, localIdBuffer %p stub!\n", requestingUser, localIdBuffer );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureStopUserRecord( const char *localId, XAppCaptureUserRecordingResult *result ) override
    {
        FIXME( "localId %p, result %p stub!\n", localId, result );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXAppCaptureImpl4

    HRESULT WINAPI XAppCaptureCancelUserRecord( const char *localId ) override
    {
        FIXME( "localId %p stub!\n", localId );
        return E_NOTIMPL;
    }

private:
    std::atomic_long ref{ 1 };
};

static XAppCaptureImpl g_x_app_capture;

IXAppCaptureImpl4 *x_app_capture_impl = static_cast<IXAppCaptureImpl4 *>(&g_x_app_capture);

class XAppCaptureMetadataImpl :
    public IXAppCaptureMetadataImpl
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXAppCaptureMetadataImpl ) )
        {
            AddRef();
            *out = static_cast<IXAppCaptureMetadataImpl *>(this);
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

    // ------------------------------------------------------------ IXAppCaptureMetadataImpl

    BOOLEAN WINAPI XAppBroadcastIsAppBroadcasting(  ) override
    {
        FIXME( "stub!\n" );
        return FALSE;
    }

    HRESULT WINAPI XAppBroadcastShowUI( XUserHandle requestingUser ) override
    {
        FIXME( "requestingUser %p stub!\n", requestingUser );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppBroadcastGetStatus( XUserHandle requestingUser, XAppBroadcastStatus *appBroadcastStatus ) override
    {
        FIXME( "requestingUser %p, appBroadcastStatus %p stub!\n", requestingUser, appBroadcastStatus );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppBroadcastRegisterIsAppBroadcastingChanged( XTaskQueueHandle queue, void *context, XAppBroadcastMonitorCallback *appBroadcastMonitorCallback, XTaskQueueRegistrationToken *token ) override
    {
        FIXME( "queue %p, context %p, appBroadcastMonitorCallback %p, token %p stub!\n", queue, context, appBroadcastMonitorCallback, token );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XAppBroadcastUnregisterIsAppBroadcastingChanged( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        FIXME( "stub!\n" );
        return TRUE;
    }

    HRESULT WINAPI XAppCaptureMetadataAddStringEvent( const char *name, const char *value, XAppCaptureMetadataPriority priority ) override
    {
        FIXME( "name %p, value %p stub!\n", name, value );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataAddInt32Event( const char *name, INT32 value, XAppCaptureMetadataPriority priority ) override
    {
        FIXME( "name %p stub!\n", name );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataAddDoubleEvent( const char *name, double value, XAppCaptureMetadataPriority priority ) override
    {
        FIXME( "name %p stub!\n", name );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataStartStringState( const char *name, const char *value, XAppCaptureMetadataPriority priority ) override
    {
        FIXME( "name %p, value %p stub!\n", name, value );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataStartInt32State( const char *name, INT32 value, XAppCaptureMetadataPriority priority ) override
    {
        FIXME( "name %p stub!\n", name );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataStartDoubleState( const char *name, double value, XAppCaptureMetadataPriority priority ) override
    {
        FIXME( "name %p stub!\n", name );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataStopState( const char *name ) override
    {
        FIXME( "name %p stub!\n", name );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataStopAllStates(  ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureMetadataRemainingStorageBytesAvailable( UINT64 *value ) override
    {
        FIXME( "value %p stub!\n", value );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XAppCaptureRegisterMetadataPurged( XTaskQueueHandle queue, void *context, XAppCaptureMetadataPurgedCallback *callback, XTaskQueueRegistrationToken *token ) override
    {
        FIXME( "queue %p, context %p, callback %p, token %p stub!\n", queue, context, callback, token );
        return E_NOTIMPL;
    }

    BOOLEAN WINAPI XAppCaptureUnRegisterMetadataPurged( XTaskQueueRegistrationToken token, BOOLEAN wait ) override
    {
        FIXME( "stub!\n" );
        return TRUE;
    }

private:
    std::atomic_long ref{ 1 };
};

static XAppCaptureMetadataImpl g_x_app_capture_metadata;

IXAppCaptureMetadataImpl *x_app_capture_metadata_impl = static_cast<IXAppCaptureMetadataImpl *>(&g_x_app_capture_metadata);
