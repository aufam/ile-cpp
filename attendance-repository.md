# Attendance Page Wiring Guide

The Attendance page is a self-service facial-verification UI with two
root-level modes:

- `attendance?mode=checkin`
- `attendance?mode=checkout`

`ile::html::Attendance(employee, branch, mode)` renders the shared application
shell and includes `static/attendance.js`. The page and mock data are in place;
the attendance page routes and recognition/attendance processing remain backend
work.

## GET `/attendance`

1. Apply the existing session middleware and get the authenticated
   `ile::Employee`.
2. Read and validate `mode` from the query string. Accept only `checkin` and
   `checkout`; default to `checkin`.
3. Load the employee's branch for the shell. Management and HR have no assigned
   branch, so supply an empty `ile::Branch` or a suitable organization label.
4. Return `ile::html::Attendance(employee, branch, mode)` as HTML.

The mode tabs already navigate between the two query-string URLs. The sample
schedule and today's attendance summary on the page are clearly marked demo
data; replace them with real schedule/status data when that backend is ready.

## POST `/api/face/similarity`

The page asks for camera permission after the user selects **Aktifkan kamera &
mulai**. While scanning, `static/attendance.js`:

1. Draws a downscaled frame from the live video as a JPEG.
2. Sends a `multipart/form-data` POST to the relative URL
   `api/face/similarity`. It includes `face` (the JPEG file) and `mode`
   (`checkin` or `checkout`).
3. Waits for that request to finish before sending the next frame. It never has
   two recognition requests in flight. It waits briefly between completed
   requests and stops polling if the server responds with `recorded: true`.

The existing route in `src/main.cpp` already has multipart and session
middleware, but currently only reads the `face` part and returns placeholder
text. Extend it to read and validate `mode`, run recognition, apply the
attendance rules, and return a defined response. Do not set the multipart
`Content-Type` header in browser code; `fetch` supplies the boundary.

The existing `attendances.type` seed convention is `0` for check-in and `1` for
check-out. The table also requires date, time, latitude, and longitude, so the
handler must obtain valid location values according to the application's
attendance policy; the UI does not request geolocation.

### Suggested response contract

The client accepts either JSON or plain text while the response model is being
finalized. A useful JSON contract would be:

```json
{
  "matched": true,
  "employee_name": "Lisa",
  "confidence": 0.94,
  "recorded": true,
  "message": "Check-in berhasil dicatat."
}
```

For a non-match, return `matched: false`, `recorded: false`, and a user-safe
`message`. Use non-2xx responses with a JSON `message` for request errors. The
UI displays the message as text, shows a confidence value when supplied, and
only announces that attendance was recorded when `recorded` is `true`.

## Backend safeguards

- Derive the employee identity from the authenticated session; never accept an
  employee ID from the browser as proof of identity.
- Validate the mode, image MIME type, size, and decoded image before processing.
- Apply the existing attendance rules (for example, duplicate check-in/out and
  schedule validation) transactionally.
- Make repeated frames idempotent: the browser intentionally sends successive
  frames until it receives a recorded result.
- Avoid retaining biometric frames unless retention is explicitly required and
  disclosed. The UI explains that server-side processing and retention follow
  backend policy.

## Mock and test pages

Use the HTML playground to render either mode:

```sh
carton run --bin=test attendance-checkin
carton run --bin=test attendance-checkout
```

The generated previews are `static/mock-11.html` and `static/mock-12.html`.
They are ignored by the current `.gitignore` pattern for generated mock pages.
