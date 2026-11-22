/*
 * Xbox Game runtime Library
 *  xodus-service client (Xodus fork, not upstream): XSTS tokens and the account identity,
 *  over the service's Unix socket (XML message XSTS_TOKEN_REQUEST=5).
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 */

#ifndef __XGAMERUNTIME_XODUSSERVICE_H__
#define __XGAMERUNTIME_XODUSSERVICE_H__

#include "../private.h"

#include <string>

namespace XodusService
{
    // XSTS token for url (empty if the URL needs no token). force skips the service's cache.
    HRESULT GetToken( const char *url, bool force, std::string &token );

    struct Identity
    {
        UINT64 xuid;
        std::string gamertag;
    };

    // Account identity, requested only once. Without the service: local user (XUID 0x9000000C0FFEE, "Player").
    // XODUS_GAMERTAG takes precedence for the name.
    const Identity &GetIdentity();
}

#endif
