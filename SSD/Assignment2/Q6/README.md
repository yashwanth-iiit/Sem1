Q6 — Event & View Tracker (Demo)

What this does
- Implements a JavaScript tracker that captures user events as required by Q6:
  - Timestamp_of_click/view
  - type_of_event (click/view/change)
  - event_object (drop_down/image/text/button/etc.)
- Logs entries to browser console and stores them in an internal array.

How to run
1. Start a local server from the repository root (if not already running):

   python3 -m http.server 8080

2. Open the demo page in your browser:

   http://localhost:8080/Q6/index.html

Notes & assumptions
- View tracking observes elements with class `track-view` and logs when at least 50% of the element is visible.
- Clicks and change events are captured globally across the page.
- The tracker prints structured objects to the console; this is by design per the assignment which asks to print to local browser console.

API
- `Q6.dump()` — prints a table of collected logs
- `Q6.clear()` — clears internal logs
- `Q6.getLogs()` — returns a shallow copy of logs array
