Event Management Application :


- A terminal-based application for managing a cultural venue's rooms, events, bookings, statistics, and persistent programme files. Built around extensible event types, strict scheduling and capacity enforcement, and safe file parsing.

Core Features :

  *Extensible Event Types: Supports film screenings (running time, rating), concerts (line-up, sound-check window), plays (interval), and future seasonal formats (e.g., workshops) with type-specific rules and display logic.

  *Scheduling and Bookings: Assigns events to capacity-limited rooms, prevents overlapping schedules in the same room, and blocks bookings when full.

  *Director Reporting and Statistics: Searches events by title, lists programmes by date, calculates total takings and busiest rooms, and computes min, max, and average across prices, attendances, and durations via a single reusable statistical tool.

  *Staff Administration: Restricts programme additions behind a four-letter staff access code shipped with the application.

  *Safe Persistence: Serializes and reloads the entire programme while preserving concrete event types. Hand-edited or corrupted files trigger a clear error message with the exact issue and location before exiting cleanly without loading partial data.
