#pragma once

// Minimal Module base header for TR Aura X (traurax_gatyo.h).
// The traurax module only includes this header; no Module class members are
// referenced from traurax_gatyo.h, so an empty base is sufficient to satisfy
// the include and let the NDK build proceed.
class Module {
public:
    virtual ~Module() = default;
};
