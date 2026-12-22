# SALAYTA PS4 Toolkit — Safe FTP File Manager API

## Architecture
The PS4 browser must not connect to FTP directly. Browser JavaScript cannot open arbitrary FTP sockets. A local PS4-side service is required. That service reads the GoldHEN FTP server on `127.0.0.1:2121` (or uses an equivalent privileged local filesystem API), then exposes the narrow HTTP endpoints below from the **same origin** that serves the UI.

GitHub Pages alone cannot provide these endpoints. The UI is prepared, but a compatible PS4-side service still has to be built, installed, and started.

## Scan endpoint
`POST /api/storage/scan`

Request:
```json
{"scope":"addons"}
```
Allowed scopes: `addons`, `large`, `temporary`.

Response:
```json
{
  "ok": true,
  "freeBytes": 123456789,
  "entries": [
    {
      "id": "opaque-service-generated-id",
      "name": "Example add-on",
      "path": "/user/app/example",
      "sizeBytes": 12345,
      "category": "addon",
      "reason": "Identified as an optional add-on",
      "canDelete": false
    }
  ]
}
```

The service must calculate sizes, classify conservatively, and default `canDelete` to false. In the first release, keep `canDelete` false for every item; the UI can display scan results but no deletion is enabled. Do not infer that an item is safe just because it is large or unfamiliar. A later release may expose deletion only for specifically recognized optional content after separate security review, and never for system, database, license, account, savedata, trophy, or base-game files.

## Delete endpoint
`POST /api/storage/delete`

Request:
```json
{"id":"opaque-service-generated-id","confirm":true}
```
The service must:
- Require `confirm: true`.
- Accept only an opaque ID returned by a recent scan; never accept a raw filesystem path from the browser.
- Re-resolve and validate the target immediately before deletion.
- Reject path traversal, symlinks, protected locations, changed files, and unknown IDs.
- Delete only a single explicitly approved item; no recursive directory deletion in the first release.
- Return `{"ok":true}` only after the deletion is verified.

## FTP and network safety
- Keep FTP and the local HTTP service bound to loopback/LAN only; never expose them to the public internet.
- Do not put FTP credentials in browser code.
- Do not expose arbitrary FTP commands, shell commands, or arbitrary path reads/writes.
- Use read-only scanning first. Deletion is a separate user-confirmed action.
- Log the exact target and result locally for troubleshooting.
- A scan result is informational; a file must not be called junk solely because it is large.

## Current implementation status
- Browser UI: scan view and per-item confirmation flow added.
- Local service: not yet implemented.
- Real FTP scan: not available until the PS4-side service exists and serves this UI/API from the same origin.
- Deletion: disabled for the first release; service must return `canDelete:false` for all entries.
