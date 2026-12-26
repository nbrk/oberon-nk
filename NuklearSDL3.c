#include ".obnc/NuklearSDL3.h"
#include "NuklearBridge.h"
#include "SDL3Interop.h"
#include <SDL3/SDL.h>
#include <obnc/OBNC.h>

#define NK_BOOL bool
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define NK_INCLUDE_COMMAND_USERDATA
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#include <stdbool.h>
#include "vendor/nuklear/nuklear.h"
#include "vendor/nuklear/nuklear_sdl3_renderer.h"

void NuklearSDL3__Init(void)
{
	Nuklear__Init();
	SDL3__Init();
}

static struct nk_context *ctxOf_(Nuklear__Context_ context_)
{
	return (struct nk_context *) NuklearContextRaw(context_);
}

static SDL_Event makeNativeEvent_(SDL3__Event_ event_)
{
	SDL_Event result_;

	memset(&result_, 0, sizeof result_);
	if (event_ == NULL) {
		return result_;
	}
	result_.type = (Uint32) event_->type_;
	result_.common.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
	switch (result_.type) {
	case SDL_EVENT_KEY_DOWN:
	case SDL_EVENT_KEY_UP:
		result_.key.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		result_.key.windowID = (SDL_WindowID) event_->windowID_;
		result_.key.key = (SDL_Keycode) event_->key_;
		result_.key.scancode = (SDL_Scancode) event_->scancode_;
		result_.key.mod = (SDL_Keymod) event_->modifiers_;
		result_.key.down = event_->down_ != 0;
		result_.key.repeat = event_->repeat_ != 0;
		break;
	case SDL_EVENT_TEXT_INPUT:
		result_.text.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		result_.text.windowID = (SDL_WindowID) event_->windowID_;
		result_.text.text = event_->text_;
		break;
	case SDL_EVENT_MOUSE_MOTION:
		result_.motion.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		result_.motion.windowID = (SDL_WindowID) event_->windowID_;
		result_.motion.x = (float) event_->x_;
		result_.motion.y = (float) event_->y_;
		result_.motion.xrel = (float) event_->xrel_;
		result_.motion.yrel = (float) event_->yrel_;
		break;
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
	case SDL_EVENT_MOUSE_BUTTON_UP:
		result_.button.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		result_.button.windowID = (SDL_WindowID) event_->windowID_;
		result_.button.x = (float) event_->x_;
		result_.button.y = (float) event_->y_;
		result_.button.button = (Uint8) event_->button_;
		result_.button.clicks = (Uint8) event_->clicks_;
		result_.button.down = event_->down_ != 0;
		break;
	case SDL_EVENT_MOUSE_WHEEL:
		result_.wheel.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		result_.wheel.windowID = (SDL_WindowID) event_->windowID_;
		result_.wheel.x = (float) event_->x_;
		result_.wheel.y = (float) event_->y_;
		result_.wheel.mouse_x = (float) event_->xrel_;
		result_.wheel.mouse_y = (float) event_->yrel_;
		result_.wheel.direction = (SDL_MouseWheelDirection) event_->direction_;
		break;
	case SDL_EVENT_WINDOW_RESIZED:
	case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
	case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
	case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
		result_.window.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		result_.window.windowID = (SDL_WindowID) event_->windowID_;
		result_.window.data1 = (Sint32) event_->data1_;
		result_.window.data2 = (Sint32) event_->data2_;
		break;
	default:
		break;
	}
	return result_;
}

Nuklear__Context_ NuklearSDL3__New_(SDL3__Object_ window_, SDL3__Object_ renderer_)
{
	SDL_Window *windowNative_;
	SDL_Renderer *rendererNative_;
	struct nk_context *context_;

	windowNative_ = (SDL_Window *) SDL3RawObject(window_);
	rendererNative_ = (SDL_Renderer *) SDL3RawObject(renderer_);
	if (windowNative_ == NULL || rendererNative_ == NULL) {
		return NULL;
	}
	context_ = nk_sdl_init(windowNative_, rendererNative_, nk_sdl_allocator());
	if (context_ == NULL) {
		return NULL;
	}
	NuklearRegisterContext(context_);
	{
		Nuklear__Context_ result_;
		result_ = NuklearContextFromRaw(context_);
		if (result_ == NULL) {
			NuklearUnregisterContext(context_);
			nk_sdl_shutdown(context_);
		}
		return result_;
	}
}

void NuklearSDL3__Shutdown_(Nuklear__Context_ *context_)
{
	struct nk_context *native_;

	if (context_ == NULL || *context_ == NULL) {
		return;
	}
	native_ = ctxOf_(*context_);
	if (native_ != NULL) {
		NuklearUnregisterContext(native_);
		nk_sdl_shutdown(native_);
	}
	NuklearInvalidateContext(*context_);
	*context_ = NULL;
}

int NuklearSDL3__HandleEvent_(Nuklear__Context_ context_, SDL3__Event_ event_)
{
	SDL_Event nativeEvent_;
	struct nk_context *nativeContext_;
	SDL_Renderer *renderer_;
	SDL_Window *window_;
	char textCopy_[64];
	OBNC_INTEGER textLen_;
	int i_;

	nativeContext_ = ctxOf_(context_);
	if (nativeContext_ == NULL || event_ == NULL) {
		return 0;
	}
	nativeEvent_ = makeNativeEvent_(event_);
	if (nativeEvent_.type == SDL_EVENT_TEXT_INPUT) {
		textLen_ = event_->textLen_;
		if (textLen_ < 0) textLen_ = 0;
		if (textLen_ > 63) textLen_ = 63;
		for (i_ = 0; i_ < (int) textLen_; i_++) {
			textCopy_[i_] = event_->text_[i_];
		}
		textCopy_[textLen_] = '\0';
		nativeEvent_.text.text = textCopy_;
	}
	window_ = SDL_GetWindowFromEvent(&nativeEvent_);
	if (window_ != NULL) {
		renderer_ = SDL_GetRenderer(window_);
		if (renderer_ != NULL) {
			SDL_ConvertEventToRenderCoordinates(renderer_, &nativeEvent_);
		}
	}
	return nk_sdl_handle_event(nativeContext_, &nativeEvent_) ? 1 : 0;
}

void NuklearSDL3__Render_(Nuklear__Context_ context_, OBNC_INTEGER antiAliasing_)
{
	if (ctxOf_(context_) != NULL) {
		nk_sdl_render(ctxOf_(context_), (enum nk_anti_aliasing) antiAliasing_);
	}
}

void NuklearSDL3__UpdateTextInput_(Nuklear__Context_ context_)
{
	if (ctxOf_(context_) != NULL) {
		nk_sdl_update_TextInput(ctxOf_(context_));
	}
}

Nuklear__Atlas_ NuklearSDL3__FontStashBegin_(Nuklear__Context_ context_)
{
	struct nk_font_atlas *atlas_;

	if (ctxOf_(context_) == NULL) {
		return NULL;
	}
	atlas_ = nk_sdl_font_stash_begin(ctxOf_(context_));
	return atlas_ == NULL ? NULL : NuklearAtlasFromRaw(atlas_);
}

void NuklearSDL3__FontStashEnd_(Nuklear__Context_ context_)
{
	if (ctxOf_(context_) != NULL) {
		nk_sdl_font_stash_end(ctxOf_(context_));
	}
}

void NuklearSDL3__MemoryMetrics_(Nuklear__Context_ context_, OBNC_INTEGER *allocated_, OBNC_INTEGER *needed_, OBNC_INTEGER *calls_)
{
	Nuklear__Metrics_ metrics_;

	NuklearGetMemoryMetrics(context_, &metrics_);
	*allocated_ = metrics_.allocated_;
	*needed_ = metrics_.needed_;
	*calls_ = metrics_.calls_;
}
