# Online: private Rockstar services for GTA VI (PS5)

How GTA VI (PPSA38500 01.002.001) talks to Rockstar's online services, and what it takes to point it at
your own server instead. This is a rough guide, not a finished product.

> Work in progress. Updated occasionally.

**Addresses** are static (relative to the module base). The game loads at `0x400000`: add that at run time.

## What you get, and what you don't

- **You get** the game's ROS "online" state: a login ticket, profile, presence, achievements progress,
  stat groups, legal policies and the GTA+ flag, all answered by your server.
- **You don't get multiplayer.** This build has no online game mode, no multiplayer scripts, no
  session / matchmaking stack and no NETWORK natives. Players in one world would mean writing your own netcode.
- Story mode never needs any of this. Every optional service failing on its own is normal.

## Overview

```
 PS5 + GTA VI                                   your server
 ------------                                   -----------
 plugin patches at boot:
   1. host string  -> your domain       ---->   <svc>-prod.<your domain>   (HTTPS, ROS .asmx XML)
   2. trust list   -> your CA                   cloud / presence / ... as needed
   3. PSN calls    -> answered locally
   4. telemetry    -> off
```

Four patches, all in memory, applied once before the game's online code starts (as early as possible
after the plugin loads).

## 1. Host swap

The game builds every service host from three strings in `.rodata`:

| Address | String | Used by |
|---|---|---|
| `0x9C598EB` | `ros.rockstargames.com` | redirect check `0x85DC380`, URL classifier `0x85A7D80`, relay host builder `0x8571F10` |
| `0x9C6BC7F` | `%s-%s.ros.rockstargames.com` | gameservices host builder `0x85DDC90`, cloud path `0x8584250` |
| `0x9C6C918` | `%s.ros.rockstargames.com` | host builder fallback |

- Replace the 21-byte `ros.rockstargames.com` in all three with **your own domain of exactly 21 characters**.
  The URL classifier compares 21 bytes, so the length has to match. Write it in place, no extra NUL.
- Hosts then become `<svc>-<env>.<your domain>`, e.g. `auth-prod.<your domain>`.
  - Services by flag: 1 `auth`, 2 `feed`, 4 `ps`, 8 `cs`, 16 `tm`, 32 `prs`, 64 `RichPresence`.
  - Environment table `0x9ED4CF8`: `dev`, `cert`, `prod` (retail uses `prod`).
- Separate strings that are **not** covered by the swap and should be patched or blocked too:
  `cloud.rockstargames.com` (`0x9C54DEC`), `%s.scauth.rockstargames.com` (`0x9C5898D`),
  `signin.rockstargames.com` (`0x9C55CF2`). If you leave them, the game still looks them up and
  connects towards Rockstar. Swap them for same-length names on your domain, or answer them with your DNS.
- Redirects: on a 3xx the `Location` header must contain the host string, or the redirect is dropped.
- A host override table also exists (`byte_E4312F0`, count `dword_E433AF0`, 320-byte entries
  `{host[64], pattern[256]}` with `*` / `?` wildcards). The ticket reply's `Services` list probably fills it,
  which would let the server redirect single services.

Code: unlock the page (`mprotect` RW), `memcpy` the 21 bytes, read them back, restore RX/R.

## 2. Certificates

The HTTPS context (`0x2BA99F0`) verifies the server (`verify = PEER`) against a bundled PEM root list at
**`0x9E8EA50`**: 18,062 bytes, 13 public CAs, the first being the Entrust 2048 root
(`-----BEGIN CERTIFICATE-----\nMIIEKjCCAxKgAwIBAgIE...`). TLS verification stays on; you change what it trusts.

**What to do:** overwrite that list in memory with your own CA (PEM), zero-padded to the original size.

- Find the start by its first line, find the last `-----END CERTIFICATE-----\n` of the list, zero the whole
  range, copy your PEM in. Your PEM must be smaller than 18,062 bytes (one or two certs is ~1.5 to 3 KB).
- The P2P relay context (`0x8571F10`) pins its own Rockstar certificate (`0x9E8E2F0`). Leave it unless you
  run relays.

**Certificate setup (recommended):**

1. A **private root CA**, kept offline:
   - RSA 2048 or 4096 (or ECDSA P-256), SHA-256.
   - `basicConstraints = critical, CA:TRUE, pathlen:0`.
   - `keyUsage = critical, keyCertSign, cRLSign`.
   - **`nameConstraints = critical, permitted;DNS:.<your domain>`**, so the CA can only ever sign your own names.
   - Long validity (10 years), so the patched trust list never expires under your players.
   - This CA's PEM is what goes into the game's trust list.
2. A **server certificate** signed by that CA:
   - `CN = <your domain>`, `subjectAltName = DNS:<your domain>, DNS:*.<your domain>`.
   - `basicConstraints = critical, CA:FALSE`, `keyUsage = digitalSignature, keyEncipherment`, `extendedKeyUsage = serverAuth`.
   - Shorter validity (1 year); rotate it without touching the plugin.
3. Serve the full chain (server cert + CA) on every host.

Example (OpenSSL):

```sh
openssl req -x509 -newkey rsa:2048 -sha256 -days 3650 -nodes -keyout ca.key -out ca.pem \
  -subj "/CN=My ROS CA" \
  -addext "basicConstraints=critical,CA:TRUE,pathlen:0" \
  -addext "keyUsage=critical,keyCertSign,cRLSign" \
  -addext "nameConstraints=critical,permitted;DNS:.example-ros-host.net"

openssl req -newkey rsa:2048 -sha256 -nodes -keyout server.key -out server.csr -subj "/CN=example-ros-host.net"
openssl x509 -req -in server.csr -CA ca.pem -CAkey ca.key -CAcreateserial -days 365 -sha256 -out server.pem \
  -extfile <(printf "subjectAltName=DNS:example-ros-host.net,DNS:*.example-ros-host.net\nbasicConstraints=critical,CA:FALSE\nkeyUsage=digitalSignature,keyEncipherment\nextendedKeyUsage=serverAuth")
```

Avoid: shipping a self-signed leaf as the only trusted cert (no rotation without a new plugin), or a CA with
no name constraints (anyone holding its key can impersonate any site to that context).

## 3. PSN: answer the calls locally

The ROS login posts a PSN id token, so on a console that isn't (or shouldn't be) talking to PSN, these
imports have to be answered by the plugin. Hook the GOT slots (or the PLT stubs) and return fixed values:

| Import | GOT slot | Return |
|---|---|---|
| `sceNpGetState` | `0xA3EABA8` | 2 (signed in) |
| `sceNpCheckNpReachability` | `0xA3EAD78` | 0 |
| `sceNpRegisterNpReachabilityStateCallback` / `sceNpRegisterStateCallbackA` | `0xA3EAD68` / `0xA3EAFC0` | 0 (store, never fire) |
| `sceNpCheckCallback` | `0xA3EAFD0` | 0 |
| `sceNpGetOnlineId` | `0xA3EABB0` | your player's name |
| `sceNpGetAccountIdA` | `0xA3EA328` | your player's 64-bit id |
| `sceNpGetAccountCountryA` / `sceNpGetAccountAge` | `0xA3EA828` / `0xA3EAC18` | `"us"` / an adult age |
| `sceNpAuthCreateAsyncRequest` / `PollAsync` / `DeleteRequest` | `0xA3EABE0` / `0xA3EABF8` / `0xA3EABF0` | fixed id, "finished" |
| `sceNpCreateAsyncRequest` / `sceNpPollAsync` / `sceNpDeleteRequest` | `0xA3EAC10` / `0xA3EAC30` / `0xA3EAC28` | fixed id, "finished" |
| **`sceNpAuthGetIdTokenV3`** | `0xA3EAC08` | **a token your server understands** (a JWT you signed, or a session key) |
| `sceNpAuthGetAuthorizationCodeV3` | `0xA3EABE8` | same token (used by the `CreateTicketNp5` login) |
| `sceCommonDialogInitialize` | `0xA3EAC48` | 0 |
| `sceUserServiceGetEvent` | `0xA3EAFD8` | `0x80960007` (no event) |

- Scopes the game asks for: `psn:s2s openid id_token:psn.basic_claims id_token:duid`.
- **WebApi2** (`sceNpWebApi2CreateRequest` `0xA3EAE78`, `SendRequest` `0xA3EAE80`, `ReadData` `0xA3EAE88`,
  `DeleteRequest` `0xA3EAE70`): PSN web API calls (entitlements, friends, sessions...). Answer the few the game
  needs locally (empty friends / blocks lists, no restrictions) rather than forwarding them anywhere.
- `sceNpCheckPlus` is not imported: there is no PS Plus gate in this build.

How the token gets to your server: your player signs in to your service from the plugin (a key file on
the console, your own login API), gets back a name, id and session token, and the hooks above hand those
to the game. Keep it minimal: no console ids, no hardware ids.

## 4. Telemetry

Turn it off. The simplest way is the server reply to `Telemetry.asmx/GetTelemetryClientConfig`:
`<Status>1</Status><IsTelemetryEnabled>false</IsTelemetryEnabled>`.

In the client: the telemetry state reset is at `0x859E620`, and the config request task starts at `0x85B5530`.
Don't force telemetry on: with it on and pointed at your server, the game streams every metric it has.

## 5. The protocol

Same family as GTA V's ROS.

- **URLs:** `https://<svc>-prod.<your domain>/arc/11/gameservices/<service>.asmx/<Method>`
  (title `arc`, version `11`, platform `ps5`). Path builder `0x85DE080`.
- **Cloud:** `https://<cloud host>/cloud/11/cloudservices/<ns>/...`, namespaces `members`, `ugc`, `titles`,
  `global`, `gsinfo`, `gsjoin`. Sent with an `Scs-Ticket` header. First request:
  `titles/arc/all/config/main-templates-1.json` (404 is fine).
- **User-Agent:** `ros ` + base64(4 random bytes K + XOR-with-K of `e=%d,t=%s,p=ps5,v=%d[,s=%ld,a=%d]`).
  Decode it to get environment, title, platform, version, session and account.
- **Request headers:** `ros-SecurityFlags`, `ros-SessionTicket`, `ros-Challenge` (8 random bytes, base64),
  `ros-HeadersHmac` (HMAC-SHA1 over the headers, base64).
- **Response HMAC:** if you send `ros-HeadersHmac` it must verify. The easy route is to send none and keep
  security flag bit 1 off (`DisabledSecurityFlags` in the ticket). The full route is GTA V's scheme; the key
  material is an obfuscated 64-byte constant at `0x82DE350`.
- **Body:** XML. `<Status>1</Status>` = success. Errors: `<Status>0</Status><Error Code="..." CodeEx="..."/>`.
  A non-XML body (like an HTML 404 page) fails the task.

```xml
<?xml version="1.0" encoding="utf-8"?>
<Response xmlns="CreateTicketResponse">
  <Status>1</Status>
  ...
</Response>
```

### Endpoints

| Method | Needed | Reply |
|---|---|---|
| `auth.asmx/CreateTicketNpIdToken` (form: `ticket`, `platformName=ps5`, `idToken`) | **yes**, no ticket = offline | `Ticket`, `SecsUntilExpiration`, `PlayerAccountId`, `SessionKey` (base64 16 bytes) required; add `PosixTime`, `RockstarAccount/RockstarId` + `Nickname`, `Services Count="0"`, `SessionTicket` |
| `auth.asmx/CreateTicketNp5` (form: `ticket`, `platformName=ps5`, `authCode`, `issuerId`) | alternative login | same as above |
| `legalpolicies.asmx/GetAcceptedVersion` | probably gates the online state | `<Version>n</Version>` (a high number) |
| `legalpolicies.asmx/AcceptVersion` | after a terms prompt | `Status 1` |
| `Telemetry.asmx/GetTelemetryClientConfig` | optional | `IsTelemetryEnabled=false` |
| `Telemetry.asmx/SubmitManyCompressed` | optional | `SecsUntilNextWrite`, `CurrentVersion` |
| `presence.asmx/GetPresenceServers` | presence / invites | `Result` with `Item`s: `Host` (`name:port`), `IsSecure`, `IsXblSg` |
| `Presence.asmx/SignOut`, `ReplaceAttributes`, `Subscribe`, `GetMessages` | presence | `Status 1` (GetMessages: `Messages` / `Item` / `Total` / `Count`) |
| `GeoLocation.asmx/GetLocationInfoFromIP` | optional | `LocInfo` {`RegionCode`, `Longitude`, `Latitude`, `CountryCode`}, `RelaysList` |
| `Achievements.asmx/GetAchievementsProgress` | optional | `<Result Count="0" Total="0"/>` or `a` items (`id`, `p`, `o`, `c`) |
| `achievements.asmx/SynchronizeProgress`, `AwardAchievements` | optional | `Status 1` |
| `ProfileStatGroups.asmx/Init` | optional | `ClientConfigUrl` (becomes the next method; may be empty) |
| `ProfileStatGroups.asmx/SubmitUpdateWithHeader`, `ResetPlayerStatsSp` | optional | `DisabledStatGroupIds`, `ClientConfigVersionId` |
| `entitlements.asmx/GetSubscriptionDataPSN` | optional (GTA+) | `<Active>false</Active>` |
| `entitlements.asmx/RequestSubscriptionScanNpAsync` | optional | `Status 1` |
| `accounts.svc/GetScAuthLinkToken` | optional | `Status` + `Result` |
| `DeviceLink.asmx/CreateFormatted`, `Query`, `Cancel` | account link (QR) | `DeviceLinkStatus`, `DeviceCode`, `UserCode`, `VerificationUri`, ... |
| `feedstaticcontent.asmx/GetFilteredContentCollectionForPlayerAccount` | optional | `Status 1` |

Error codes the client knows: `AuthenticationFailed`, `InvalidArgument`, `InvalidData`, `DoesNotExist`,
`NotAllowed`, `AlreadyExists`, `OutOfRange`, `SystemError`, `InvalidCredentials`. `AuthenticationFailed` +
`CodeEx="Ticket"` makes the client renew its ticket.

Ticket events the client handles: `ros.ticket.renew`, `ros.ticket.invalidate`, `ros.sc.membership.changed`,
`ros.entitlement.changed`, `ros.account.link` / `unlink`, `ros.cloud.file.changed`.

## 6. Order at boot

1. Check the build (the `GTAVI` marker and the stubs you hook match), so a game update never gets half patched.
2. Host strings (section 1).
3. Trust list (section 2).
4. PSN hooks (section 3). Read every write back; undo everything if one fails.
5. Server: DNS for `*.<your domain>` to your box, HTTPS with the chain from section 2, the endpoints from section 5.

## Safety

- Sign plugin updates and serve them over HTTPS; never update from plain HTTP or with a hash from the same reply.
- Keep the CA key offline and name-constrained.
- Don't forward PSN web API traffic or identifiers anywhere; answer locally.
- Send the server only what it needs (a name, an id, a session token).
- Keep telemetry off.
- Rockstar's and Sony's terms don't allow this on their services: keep it on your own servers and offline consoles.
