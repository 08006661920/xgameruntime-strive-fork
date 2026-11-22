/*
 * Xbox Game runtime Library
 *  GDK Component: System API -> XAccessibility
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

class XAccessibilityImpl :
    public IXAccessibilityImpl2
{
public:
    HRESULT WINAPI QueryInterface( REFIID iid, void **out ) noexcept override
    {
        TRACE( "iface %p, iid %s, out %p.\n", this, debugstr_guid( &iid ), out );

        if (!out) return E_POINTER;
        *out = nullptr;

        if ( iid == __uuidof( IUnknown ) ||
             iid == __uuidof( IXAccessibilityImpl ) ||
             iid == __uuidof( IXAccessibilityImpl2 ) )
        {
            AddRef();
            *out = static_cast<IXAccessibilityImpl2 *>(this);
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

    // ------------------------------------------------------------ IXAccessibilityImpl

    HRESULT WINAPI XClosedCaptionGetProperties( XClosedCaptionProperties *props ) override
    {
        FIXME( "props %p stub!\n", props );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XClosedCaptionSetEnabled( BOOLEAN enabled ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XHighContrastGetMode( XHighContrastMode *mode ) override
    {
        FIXME( "mode %p stub!\n", mode );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechToTextSetPositionHint( XSpeechToTextPositionHint position ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechToTextSendString( const char *speakerName, const char *content, XSpeechToTextType type ) override
    {
        FIXME( "speakerName %p, content %p stub!\n", speakerName, content );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerEnumerateInstalledVoices( void *context, XSpeechSynthesizerInstalledVoicesCallback *callback ) override
    {
        FIXME( "context %p, callback %p stub!\n", context, callback );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerCreate( XSpeechSynthesizerHandle *speechSynthesizer ) override
    {
        FIXME( "speechSynthesizer %p stub!\n", speechSynthesizer );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerCloseHandle( XSpeechSynthesizerHandle speechSynthesizer ) override
    {
        FIXME( "speechSynthesizer %p stub!\n", speechSynthesizer );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerSetDefaultVoice( XSpeechSynthesizerHandle speechSynthesizer ) override
    {
        FIXME( "speechSynthesizer %p stub!\n", speechSynthesizer );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerSetCustomVoice( XSpeechSynthesizerHandle speechSynthesizer, const char *voiceId ) override
    {
        FIXME( "speechSynthesizer %p, voiceId %p stub!\n", speechSynthesizer, voiceId );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerCreateStreamFromText( XSpeechSynthesizerHandle speechSynthesizer, const char *text, XSpeechSynthesizerStreamHandle *speechSynthesisStream ) override
    {
        FIXME( "speechSynthesizer %p, text %p, speechSynthesisStream %p stub!\n", speechSynthesizer, text, speechSynthesisStream );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerCloseStreamHandle( XSpeechSynthesizerStreamHandle speechSynthesisStream ) override
    {
        FIXME( "speechSynthesisStream %p stub!\n", speechSynthesisStream );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerGetStreamDataSize( XSpeechSynthesizerStreamHandle speechSynthesisStream, SIZE_T *bufferSize ) override
    {
        FIXME( "speechSynthesisStream %p, bufferSize %p stub!\n", speechSynthesisStream, bufferSize );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerGetStreamData( XSpeechSynthesizerStreamHandle speechSynthesisStream, SIZE_T bufferSize, void *buffer, SIZE_T *bufferUsed ) override
    {
        FIXME( "speechSynthesisStream %p, buffer %p, bufferUsed %p stub!\n", speechSynthesisStream, buffer, bufferUsed );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechToTextBeginHypothesisString( const char *speakerName, const char *content, XSpeechToTextType type, UINT32 *hypothesisId ) override
    {
        FIXME( "speakerName %p, content %p, hypothesisId %p stub!\n", speakerName, content, hypothesisId );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechToTextUpdateHypothesisString( UINT32 hypothesisId, const char *content ) override
    {
        FIXME( "content %p stub!\n", content );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechToTextFinalizeHypothesisString( UINT32 hypothesisId, const char *content ) override
    {
        FIXME( "content %p stub!\n", content );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechToTextCancelHypothesisString( UINT32 hypothesisId ) override
    {
        FIXME( "stub!\n" );
        return E_NOTIMPL;
    }

    HRESULT WINAPI XSpeechSynthesizerCreateStreamFromSsml( XSpeechSynthesizerHandle speechSynthesizer, const char *ssml, XSpeechSynthesizerStreamHandle *speechSynthesisStream ) override
    {
        FIXME( "speechSynthesizer %p, ssml %p, speechSynthesisStream %p stub!\n", speechSynthesizer, ssml, speechSynthesisStream );
        return E_NOTIMPL;
    }


    // ------------------------------------------------------------ IXAccessibilityImpl2

private:
    std::atomic_long ref{ 1 };
};

static XAccessibilityImpl g_x_accessibility;

IXAccessibilityImpl2 *x_accessibility_impl = static_cast<IXAccessibilityImpl2 *>(&g_x_accessibility);
