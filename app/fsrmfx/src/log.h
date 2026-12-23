#pragma once
// One line per call on stderr, prefixed "fsrmfx:". Under the launcher the game's stderr ends up in the
// launcher log, so these lines show what the bridge did. Rate-limit callers that run every frame.
void mfx_log(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
