---
area: server
type: fixed
audience: admins
title: Saving every character at once no longer freezes the world again every 15 minutes
---
After `.saveall`, every character was saved again in the same instant at each autosave, so a large realm could freeze again every 15 minutes for more than an hour. The next autosaves are now spread out. The save itself still takes as long as before.
