# SALAYTA PS4 Toolkit — Local Agent API

## Purpose

The browser UI is designed to run on the PS4. A small local diagnostic service must serve the UI and this API from the **same origin**. This avoids relying on cross-origin requests from GitHub Pages to a private HTTP address.

The current GitHub Pages build is only the front end. It does not install or run a PS4 payload and it cannot read console internals by itself.

## Required first endpoint

### GET /api/status

Return JSON:

```json
{
  "ok": true,
  "model": "PS4 Pro",
  "firmware": "12.52",
  "goldhen": "2.4b18.14",
  "uptime": "unknown"
}
```

Fields other than `ok` are optional. Values must be obtained from the console/service; do not invent values.

## Future diagnostic endpoint

### GET /api/diagnostics

Return only information the service can safely and reliably obtain. Suggested shape:

```json
{
  "ok": true,
  "checks": [
    {
      "id": "goldhen",
      "status": "available",
      "summary": "GoldHEN service responded"
    }
  ]
}
```

Allowed status values: `available`, `warning`, `unavailable`, `unknown`.


## Live diagnostics endpoint

### GET /api/diagnostics

Return only checks the local service actually performed:

```json
{
  "ok": true,
  "checks": [
    {
      "id": "ftp",
      "label": "GoldHEN FTP",
      "status": "available",
      "summary": "Local FTP service responded"
    },
    {
      "id": "storage",
      "label": "Storage",
      "status": "unknown",
      "summary": "Storage information is not available"
    }
  ]
}
```

Allowed status values: `available`, `warning`, `unavailable`, `unknown`. The UI displays returned checks; it does not infer or fabricate hardware telemetry.

## Safety and implementation notes

- Do not treat GoldHEN BinLoader port 9090 as an HTTP API. It is a binary payload loader.
- GoldHEN documents FTP on 2121, BinLoader on 9090, and Klog on 3232; none of these is the JSON endpoint defined above.
- Do not expose arbitrary shell execution, file deletion, package installation, or write operations through this API.
- Start with read-only diagnostics. Any later action that changes console state must require a separate explicit confirmation and a narrowly scoped implementation.
- The service should bind to the console's LAN interface only, not expose itself to the public internet.
- Validate all inputs and return JSON with an appropriate HTTP status.
- The UI expects `GET /api/status` from the same origin that serves `index.html`.
