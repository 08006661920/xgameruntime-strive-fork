/*
 * Xbox Game runtime Library
 *  xodus-service client (see XodusService.h). C++ port of xodus_net.c.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 */

#include <winsock2.h>
#include <afunix.h>

#include "XodusService.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

namespace
{
    constexpr UINT32 XmlMagic = 0x58445358;
    constexpr UINT8 MsgXstsRequest = 5;
    constexpr UINT64 LocalXuid = 0x0009000000C0FFEEull;

    std::string GetEnv( const char *name )
    {
        char buf[MAX_PATH];
        DWORD len = GetEnvironmentVariableA( name, buf, sizeof(buf) );
        return (len && len < sizeof(buf)) ? std::string( buf, len ) : std::string();
    }

    std::string XmlEscape( const char *in )
    {
        std::string out;
        for (; *in; in++)
        {
            switch (*in)
            {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default: out += *in;
            }
        }
        return out;
    }

    // Text between <name> and </name>; empty if missing (or given as <name/>).
    std::string XmlField( const std::string &body, const char *name )
    {
        std::string open = std::string( "<" ) + name + ">", close = std::string( "</" ) + name + ">";
        size_t p = body.find( open );
        if (p == std::string::npos) return {};
        p += open.size();
        size_t e = body.find( close, p );
        return e == std::string::npos ? std::string() : body.substr( p, e - p );
    }

    bool SendAll( SOCKET s, const char *buf, int len )
    {
        while (len > 0)
        {
            int r = send( s, buf, len, 0 );
            if (r <= 0) return false;
            buf += r; len -= r;
        }
        return true;
    }

    bool RecvAll( SOCKET s, char *buf, int len )
    {
        while (len > 0)
        {
            int r = recv( s, buf, len, 0 );
            if (r <= 0) return false;
            buf += r; len -= r;
        }
        return true;
    }

    struct Reply
    {
        std::string token, xuid, gamertag;
    };

    // Asks the service for a token for url (or only the identity if url is "").
    HRESULT Call( const char *url, bool force, Reply &reply )
    {
        std::string title = GetEnv( "XODUS_TITLE_ID" ), app = GetEnv( "XODUS_MSA_APP_ID" );
        if (title.empty() || app.empty()) return E_FAIL;

        // XODUS_SOCKET = full Unix path of the socket (Wine doesn't always pass XDG_RUNTIME_DIR)
        std::string path = GetEnv( "XODUS_SOCKET" );
        if (path.empty())
        {
            path = GetEnv( "XDG_RUNTIME_DIR" );
            if (path.empty()) return E_FAIL;
            path += "/xodus.sock";
        }

        std::string body = "<XstsTokenRequest><TitleId>" + title + "</TitleId><MsaAppId>" + app +
                           "</MsaAppId><Url>" + XmlEscape( url ) + "</Url><ForceRefresh>" +
                           (force ? "true" : "false") + "</ForceRefresh></XstsTokenRequest>";
        if (body.size() > 0xffff) return E_INVALIDARG;

        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        snprintf( addr.sun_path, sizeof(addr.sun_path), "Z:%s", path.c_str() );
        for (char *c = addr.sun_path; *c; c++) if (*c == '/') *c = '\\';

        static std::once_flag wsa_once;
        std::call_once( wsa_once, [] { WSADATA wsa; WSAStartup( MAKEWORD( 2, 2 ), &wsa ); } );

        SOCKET s = socket( AF_UNIX, SOCK_STREAM, 0 );
        if (s == INVALID_SOCKET)
        {
            ERR( "socket AF_UNIX: %d.\n", WSAGetLastError() );
            return E_FAIL;
        }

        HRESULT hr = E_FAIL;
        UINT8 hdr[8];
        int len = static_cast<int>(body.size());
        std::string resp;

        if (connect( s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr) ))
        {
            ERR( "could not connect to %s: %d (is xodus-service running?).\n", addr.sun_path, WSAGetLastError() );
            goto done;
        }

        hdr[0] = XmlMagic & 0xff; hdr[1] = (XmlMagic >> 8) & 0xff; hdr[2] = (XmlMagic >> 16) & 0xff; hdr[3] = XmlMagic >> 24;
        hdr[4] = MsgXstsRequest; hdr[5] = 0;
        hdr[6] = len & 0xff; hdr[7] = (len >> 8) & 0xff;
        if (!SendAll( s, reinterpret_cast<char *>(hdr), 8 ) || !SendAll( s, body.data(), len )) goto done;
        if (!RecvAll( s, reinterpret_cast<char *>(hdr), 8 )) goto done;

        len = hdr[6] | (hdr[7] << 8);
        if (!len) { ERR( "the service returned no token for %s.\n", url ); goto done; }
        resp.resize( len );
        if (!RecvAll( s, resp.data(), len )) goto done;

        reply.token = XmlField( resp, "Token" );
        reply.xuid = XmlField( resp, "Xuid" );
        reply.gamertag = XmlField( resp, "Gamertag" );
        // Never log the token: only its length.
        TRACE( "%s -> %u-byte token.\n", url, static_cast<unsigned>(reply.token.size()) );
        hr = S_OK;

    done:
        closesocket( s );
        return hr;
    }
}

HRESULT XodusService::GetToken( const char *url, bool force, std::string &token )
{
    Reply reply;
    HRESULT hr = Call( url, force, reply );
    if (SUCCEEDED( hr )) token = std::move( reply.token );
    return hr;
}

const XodusService::Identity &XodusService::GetIdentity()
{
    static Identity identity{ LocalXuid, "Player" };
    static std::once_flag once;

    std::call_once( once, []
    {
        Reply reply;
        UINT64 xuid = 0;
        if (SUCCEEDED( Call( "", false, reply ) ) && !reply.xuid.empty() && !reply.gamertag.empty())
            xuid = _strtoui64( reply.xuid.c_str(), nullptr, 10 );

        if (xuid)
        {
            identity.xuid = xuid;
            identity.gamertag = reply.gamertag;
            TRACE( "real account identity.\n" );
        }
        else WARN( "no identity from the service, using the local one.\n" );

        std::string gt = GetEnv( "XODUS_GAMERTAG" );
        if (!gt.empty()) identity.gamertag = gt;
    } );

    return identity;
}
