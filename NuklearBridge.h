#ifndef NUKLEAR_BRIDGE_H
#define NUKLEAR_BRIDGE_H

#include <obnc/OBNC.h>

typedef struct Nk__ContextDesc_ *Nk__Context_;
typedef struct Nk__FontDesc_ *Nk__Font_;
typedef struct Nk__AtlasDesc_ *Nk__Atlas_;

typedef struct Nk__Metrics_ {
	OBNC_INTEGER allocated_, needed_, calls_;
} Nk__Metrics_;

void *NuklearContextRaw(Nk__Context_ context_);
void *NuklearFontRaw(Nk__Font_ font_);
void *NuklearAtlasRaw(Nk__Atlas_ atlas_);
void *NuklearWindowRaw(void);

Nk__Context_ NuklearContextFromRaw(void *context_);
Nk__Font_ NuklearFontFromRaw(void *font_);
Nk__Atlas_ NuklearAtlasFromRaw(void *atlas_);
void NuklearInvalidateContext(Nk__Context_ context_);

void NuklearRenderFrame(Nk__Context_ context_, OBNC_INTEGER antiAliasing_);
void NuklearGetMemoryMetrics(Nk__Context_ context_, Nk__Metrics_ *metrics_);

void NuklearRegisterContext(void *context_);
void NuklearUnregisterContext(void *context_);

#endif
