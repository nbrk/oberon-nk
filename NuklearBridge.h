#ifndef NUKLEAR_BRIDGE_H
#define NUKLEAR_BRIDGE_H

#include <obnc/OBNC.h>

typedef struct Nuklear__ContextDesc_ *Nuklear__Context_;
typedef struct Nuklear__FontDesc_ *Nuklear__Font_;
typedef struct Nuklear__AtlasDesc_ *Nuklear__Atlas_;

typedef struct Nuklear__Metrics_ {
	OBNC_INTEGER allocated_, needed_, calls_;
} Nuklear__Metrics_;

void *NuklearContextRaw(Nuklear__Context_ context_);
void *NuklearFontRaw(Nuklear__Font_ font_);
void *NuklearAtlasRaw(Nuklear__Atlas_ atlas_);
void *NuklearWindowRaw(void);

Nuklear__Context_ NuklearContextFromRaw(void *context_);
Nuklear__Font_ NuklearFontFromRaw(void *font_);
Nuklear__Atlas_ NuklearAtlasFromRaw(void *atlas_);
void NuklearInvalidateContext(Nuklear__Context_ context_);

void NuklearRenderFrame(Nuklear__Context_ context_, OBNC_INTEGER antiAliasing_);
void NuklearGetMemoryMetrics(Nuklear__Context_ context_, Nuklear__Metrics_ *metrics_);

void NuklearRegisterContext(void *context_);
void NuklearUnregisterContext(void *context_);

#endif
