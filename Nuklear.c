#include ".obnc/Nuklear.h"
#include "NuklearBridge.h"
#include "NuklearConfig.h"
#include <obnc/OBNC.h>
#include <SDL3/SDL.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define NK_IMPLEMENTATION
#include "vendor/nuklear/nuklear.h"
#define NK_SDL3_RENDERER_IMPLEMENTATION
#include "vendor/nuklear/nuklear_sdl3_renderer.h"

const int Nuklear__ContextDesc_id;
const int *const Nuklear__ContextDesc_ids[1] = {&Nuklear__ContextDesc_id};
const OBNC_Td Nuklear__ContextDesc_td = {Nuklear__ContextDesc_ids, 1};

const int Nuklear__FontDesc_id;
const int *const Nuklear__FontDesc_ids[1] = {&Nuklear__FontDesc_id};
const OBNC_Td Nuklear__FontDesc_td = {Nuklear__FontDesc_ids, 1};

const int Nuklear__AtlasDesc_id;
const int *const Nuklear__AtlasDesc_ids[1] = {&Nuklear__AtlasDesc_id};
const OBNC_Td Nuklear__AtlasDesc_td = {Nuklear__AtlasDesc_ids, 1};

const int Nuklear__Rect_id;
const int *const Nuklear__Rect_ids[1] = {&Nuklear__Rect_id};
const OBNC_Td Nuklear__Rect_td = {Nuklear__Rect_ids, 1};

const int Nuklear__Vec2_id;
const int *const Nuklear__Vec2_ids[1] = {&Nuklear__Vec2_id};
const OBNC_Td Nuklear__Vec2_td = {Nuklear__Vec2_ids, 1};

const int Nuklear__Color_id;
const int *const Nuklear__Color_ids[1] = {&Nuklear__Color_id};
const OBNC_Td Nuklear__Color_td = {Nuklear__Color_ids, 1};

void Nuklear__Init(void)
{
}

typedef struct NativeHeap_ {
	const OBNC_Td *td;
	unsigned char fields[8];
	void *native;
} NativeHeap_;

typedef struct ContextEntry_ {
	struct nk_context *context;
	struct nk_color colors[NK_COLOR_COUNT];
	unsigned char hasColors;
} ContextEntry_;

static ContextEntry_ contextEntries_[16];
static int contextEntryCount_ = 0;

static char *nkSdlDtoa_(char *str, double d)
{
	if (str == NULL) {
		return NULL;
	}
	SDL_snprintf(str, 99999, "%.17g", d);
	return str;
}

void NuklearRegisterContext(void *context_)
{
	if (context_ == NULL || contextEntryCount_ >= 16) {
		return;
	}
	contextEntries_[contextEntryCount_].context = (struct nk_context *) context_;
	{
		int i_;
		for (i_ = 0; i_ < NK_COLOR_COUNT; i_++) {
			contextEntries_[contextEntryCount_].colors[i_] = nk_default_color_style[i_];
		}
	}
	contextEntries_[contextEntryCount_].hasColors = 1;
	contextEntryCount_++;
}

void NuklearUnregisterContext(void *context_)
{
	int i_, j_;

	for (i_ = 0; i_ < contextEntryCount_; i_++) {
		if (contextEntries_[i_].context == (struct nk_context *) context_) {
			for (j_ = i_ + 1; j_ < contextEntryCount_; j_++) {
				contextEntries_[j_ - 1] = contextEntries_[j_];
			}
			contextEntryCount_--;
			return;
		}
	}
}

static struct ContextEntry_ *contextEntry_(void *context_)
{
	int i_;

	for (i_ = 0; i_ < contextEntryCount_; i_++) {
		if (contextEntries_[i_].context == (struct nk_context *) context_) {
			return &contextEntries_[i_];
		}
	}
	return NULL;
}

static void *allocNative_(const OBNC_Td *td_, void *native_)
{
	NativeHeap_ *heap_;

	heap_ = (NativeHeap_ *) OBNC_Allocate(sizeof *heap_, OBNC_REGULAR_ALLOC);
	if (heap_ == NULL) {
		return NULL;
	}
	memset(heap_, 0, sizeof *heap_);
	heap_->td = td_;
	heap_->native = native_;
	return &heap_->fields;
}

void *NuklearContextRaw(Nuklear__Context_ context_)
{
	return context_ == NULL ? NULL : ((NativeHeap_ *) ((char *) context_ - offsetof(NativeHeap_, fields)))->native;
}

void *NuklearFontRaw(Nuklear__Font_ font_)
{
	return font_ == NULL ? NULL : ((NativeHeap_ *) ((char *) font_ - offsetof(NativeHeap_, fields)))->native;
}

void *NuklearAtlasRaw(Nuklear__Atlas_ atlas_)
{
	return atlas_ == NULL ? NULL : ((NativeHeap_ *) ((char *) atlas_ - offsetof(NativeHeap_, fields)))->native;
}

Nuklear__Context_ NuklearContextFromRaw(void *context_)
{
	return context_ == NULL ? NULL : (Nuklear__Context_) allocNative_(&Nuklear__ContextDesc_td, context_);
}

Nuklear__Font_ NuklearFontFromRaw(void *font_)
{
	return font_ == NULL ? NULL : (Nuklear__Font_) allocNative_(&Nuklear__FontDesc_td, font_);
}

Nuklear__Atlas_ NuklearAtlasFromRaw(void *atlas_)
{
	return atlas_ == NULL ? NULL : (Nuklear__Atlas_) allocNative_(&Nuklear__AtlasDesc_td, atlas_);
}

void NuklearInvalidateContext(Nuklear__Context_ context_)
{
	NativeHeap_ *heap_;
	if (context_ != NULL) {
		heap_ = (NativeHeap_ *) ((char *) context_ - offsetof(NativeHeap_, fields));
		heap_->native = NULL;
	}
}

static struct nk_context *ctx_(Nuklear__Context_ context_)
{
	return (struct nk_context *) NuklearContextRaw(context_);
}

static struct nk_font *font_(Nuklear__Font_ font_)
{
	return (struct nk_font *) NuklearFontRaw(font_);
}

static struct nk_font_atlas *atlas_(Nuklear__Atlas_ atlas_)
{
	return (struct nk_font_atlas *) NuklearAtlasRaw(atlas_);
}

static struct nk_rect rectVal_(const struct Nuklear__Rect_ *r_)
{
	return nk_rect((float) r_->x_, (float) r_->y_, (float) r_->w_, (float) r_->h_);
}

static struct nk_vec2 vec2Val_(const struct Nuklear__Vec2_ *v_)
{
	return nk_vec2((float) v_->x_, (float) v_->y_);
}

static struct nk_color colorVal_(const struct Nuklear__Color_ *c_)
{
	return nk_rgba((int) c_->r_, (int) c_->g_, (int) c_->b_, (int) c_->a_);
}

static void copyRect_(struct Nuklear__Rect_ *out_, struct nk_rect value_)
{
	out_->x_ = (OBNC_REAL) value_.x;
	out_->y_ = (OBNC_REAL) value_.y;
	out_->w_ = (OBNC_REAL) value_.w;
	out_->h_ = (OBNC_REAL) value_.h;
}

static void copyVec2_(struct Nuklear__Vec2_ *out_, struct nk_vec2 value_)
{
	out_->x_ = (OBNC_REAL) value_.x;
	out_->y_ = (OBNC_REAL) value_.y;
}

static char *copyOberonString_(const char text_[], OBNC_INTEGER textLen_)
{
	size_t i_, length_;
	char *copy_;

	length_ = 0;
	if (text_ != NULL) {
		while (length_ < (size_t) textLen_ && text_[length_] != '\0') {
			length_++;
		}
	}
	copy_ = (char *) malloc(length_ + 1);
	if (copy_ == NULL) {
		return NULL;
	}
	for (i_ = 0; i_ < length_; i_++) {
		copy_[i_] = text_[i_];
	}
	copy_[length_] = '\0';
	return copy_;
}

static const nk_rune *glyphRangesVal_(OBNC_INTEGER kind_)
{
	switch (kind_) {
	case Nuklear__GlyphCyrillic_:
		return nk_font_cyrillic_glyph_ranges();
	case Nuklear__GlyphChinese_:
		return nk_font_chinese_glyph_ranges();
	case Nuklear__GlyphKorean_:
		return nk_font_korean_glyph_ranges();
	default:
		return nk_font_default_glyph_ranges();
	}
}

void Nuklear__InputBegin_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) {
		nk_input_begin(ctx_(context_));
	}
}

void Nuklear__InputMotion_(Nuklear__Context_ context_, OBNC_INTEGER x_, OBNC_INTEGER y_)
{
	if (ctx_(context_) != NULL) {
		nk_input_motion(ctx_(context_), (int) x_, (int) y_);
	}
}

void Nuklear__InputKey_(Nuklear__Context_ context_, OBNC_INTEGER key_, int down_)
{
	if (ctx_(context_) != NULL) {
		nk_input_key(ctx_(context_), (enum nk_keys) key_, down_ ? nk_true : nk_false);
	}
}

void Nuklear__InputButton_(Nuklear__Context_ context_, OBNC_INTEGER button_, OBNC_INTEGER x_, OBNC_INTEGER y_, int down_)
{
	if (ctx_(context_) != NULL) {
		nk_input_button(ctx_(context_), (enum nk_buttons) button_, (int) x_, (int) y_, down_ ? nk_true : nk_false);
	}
}

void Nuklear__InputScroll_(Nuklear__Context_ context_, OBNC_REAL x_, OBNC_REAL y_)
{
	if (ctx_(context_) != NULL) {
		nk_input_scroll(ctx_(context_), nk_vec2((float) x_, (float) y_));
	}
}

void Nuklear__InputUnicode_(Nuklear__Context_ context_, OBNC_INTEGER rune_)
{
	if (ctx_(context_) != NULL) {
		nk_input_unicode(ctx_(context_), (nk_rune) rune_);
	}
}

void Nuklear__InputEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) {
		nk_input_end(ctx_(context_));
	}
}

void Nuklear__SetDisplaySize_(Nuklear__Context_ context_, OBNC_REAL w_, OBNC_REAL h_)
{
	if (ctx_(context_) != NULL) {
		nk_set_display_size(ctx_(context_), (float) w_, (float) h_);
	}
}

void Nuklear__SetDisplayBounds_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_)
{
	if (ctx_(context_) != NULL) {
		nk_set_display_bounds(ctx_(context_), rectVal_(bounds_));
	}
}

int Nuklear__Begin_(Nuklear__Context_ context_, const char title_[], OBNC_INTEGER title_len, const struct Nuklear__Rect_ *bounds_, unsigned OBNC_INTEGER flags_)
{
	char *titleCopy_;
	int result_;

	if (ctx_(context_) == NULL) {
		return 0;
	}
	titleCopy_ = copyOberonString_(title_, title_len);
	if (titleCopy_ == NULL) {
		return 0;
	}
	result_ = nk_begin(ctx_(context_), titleCopy_, rectVal_(bounds_), (nk_flags) flags_) ? 1 : 0;
	free(titleCopy_);
	return result_;
}

int Nuklear__BeginTitled_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, const char title_[], OBNC_INTEGER title_len, const struct Nuklear__Rect_ *bounds_, unsigned OBNC_INTEGER flags_)
{
	char *nameCopy_, *titleCopy_;
	int result_;

	if (ctx_(context_) == NULL) {
		return 0;
	}
	nameCopy_ = copyOberonString_(name_, name_len);
	titleCopy_ = copyOberonString_(title_, title_len);
	if (nameCopy_ == NULL || titleCopy_ == NULL) {
		free(nameCopy_);
		free(titleCopy_);
		return 0;
	}
	result_ = nk_begin_titled(ctx_(context_), nameCopy_, titleCopy_, rectVal_(bounds_), (nk_flags) flags_) ? 1 : 0;
	free(nameCopy_);
	free(titleCopy_);
	return result_;
}

void Nuklear__End_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) {
		nk_end(ctx_(context_));
	}
}

void Nuklear__WindowSetBounds_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, const struct Nuklear__Rect_ *bounds_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return;
	nk_window_set_bounds(ctx_(context_), copy_, rectVal_(bounds_));
	free(copy_);
}

void Nuklear__WindowSetPosition_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, const struct Nuklear__Vec2_ *pos_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return;
	nk_window_set_position(ctx_(context_), copy_, vec2Val_(pos_));
	free(copy_);
}

void Nuklear__WindowSetSize_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, const struct Nuklear__Vec2_ *size_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return;
	nk_window_set_size(ctx_(context_), copy_, vec2Val_(size_));
	free(copy_);
}

void Nuklear__WindowSetFocus_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return;
	nk_window_set_focus(ctx_(context_), copy_);
	free(copy_);
}

void Nuklear__WindowClose_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return;
	nk_window_close(ctx_(context_), copy_);
	free(copy_);
}

void Nuklear__WindowCollapse_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, int collapsed_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return;
	nk_window_collapse(ctx_(context_), copy_, collapsed_ ? NK_MINIMIZED : NK_MAXIMIZED);
	free(copy_);
}

void Nuklear__WindowShow_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, int shown_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return;
	nk_window_show(ctx_(context_), copy_, shown_ ? NK_SHOWN : NK_HIDDEN);
	free(copy_);
}

void Nuklear__WindowGetBounds_(Nuklear__Context_ context_, struct Nuklear__Rect_ *bounds_, const OBNC_Td *bounds_td)
{
	(void) bounds_td;
	if (ctx_(context_) != NULL) copyRect_(bounds_, nk_window_get_bounds(ctx_(context_)));
}

void Nuklear__WindowGetPosition_(Nuklear__Context_ context_, struct Nuklear__Vec2_ *pos_, const OBNC_Td *pos_td)
{
	(void) pos_td;
	if (ctx_(context_) != NULL) copyVec2_(pos_, nk_window_get_position(ctx_(context_)));
}

void Nuklear__WindowGetSize_(Nuklear__Context_ context_, struct Nuklear__Vec2_ *size_, const OBNC_Td *size_td)
{
	(void) size_td;
	if (ctx_(context_) != NULL) copyVec2_(size_, nk_window_get_size(ctx_(context_)));
}

void Nuklear__WindowGetContentRegion_(Nuklear__Context_ context_, struct Nuklear__Rect_ *bounds_, const OBNC_Td *bounds_td)
{
	(void) bounds_td;
	if (ctx_(context_) != NULL) copyRect_(bounds_, nk_window_get_content_region(ctx_(context_)));
}

int Nuklear__WindowHasFocus_(Nuklear__Context_ context_)
{
	return ctx_(context_) != NULL && nk_window_has_focus(ctx_(context_)) ? 1 : 0;
}

int Nuklear__WindowIsHovered_(Nuklear__Context_ context_)
{
	return ctx_(context_) != NULL && nk_window_is_hovered(ctx_(context_)) ? 1 : 0;
}

int Nuklear__WindowIsAnyHovered_(Nuklear__Context_ context_)
{
	return ctx_(context_) != NULL && nk_window_is_any_hovered(ctx_(context_)) ? 1 : 0;
}

int Nuklear__WindowIsCollapsed_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return 0;
	result_ = nk_window_is_collapsed(ctx_(context_), copy_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__WindowIsClosed_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return 0;
	result_ = nk_window_is_closed(ctx_(context_), copy_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__WindowIsHidden_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return 0;
	result_ = nk_window_is_hidden(ctx_(context_), copy_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__WindowIsActive_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return 0;
	result_ = nk_window_is_active(ctx_(context_), copy_) ? 1 : 0;
	free(copy_);
	return result_;
}

void Nuklear__WindowSetScroll_(Nuklear__Context_ context_, OBNC_INTEGER x_, OBNC_INTEGER y_)
{
	if (ctx_(context_) != NULL) nk_window_set_scroll(ctx_(context_), (nk_uint) x_, (nk_uint) y_);
}

void Nuklear__WindowGetScroll_(Nuklear__Context_ context_, OBNC_INTEGER *x_, OBNC_INTEGER *y_)
{
	nk_uint x__, y__;
	x__ = 0; y__ = 0;
	if (ctx_(context_) != NULL) {
		nk_window_get_scroll(ctx_(context_), &x__, &y__);
		*x_ = (OBNC_INTEGER) x__;
		*y_ = (OBNC_INTEGER) y__;
	} else {
		*x_ = 0; *y_ = 0;
	}
}

void Nuklear__LayoutRowDynamic_(Nuklear__Context_ context_, OBNC_REAL height_, OBNC_INTEGER cols_)
{
	if (ctx_(context_) != NULL) nk_layout_row_dynamic(ctx_(context_), (float) height_, (int) cols_);
}

void Nuklear__LayoutRowStatic_(Nuklear__Context_ context_, OBNC_REAL height_, OBNC_INTEGER itemWidth_, OBNC_INTEGER cols_)
{
	if (ctx_(context_) != NULL) nk_layout_row_static(ctx_(context_), (float) height_, (int) itemWidth_, (int) cols_);
}

void Nuklear__LayoutRowBegin_(Nuklear__Context_ context_, OBNC_INTEGER format_, OBNC_REAL rowHeight_, OBNC_INTEGER cols_)
{
	if (ctx_(context_) != NULL) nk_layout_row_begin(ctx_(context_), (enum nk_layout_format) format_, (float) rowHeight_, (int) cols_);
}

void Nuklear__LayoutRowPush_(Nuklear__Context_ context_, OBNC_REAL value_)
{
	if (ctx_(context_) != NULL) nk_layout_row_push(ctx_(context_), (float) value_);
}

void Nuklear__LayoutRowEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_layout_row_end(ctx_(context_));
}

void Nuklear__LayoutSpaceBegin_(Nuklear__Context_ context_, OBNC_INTEGER format_, OBNC_REAL height_, OBNC_INTEGER widgetCount_)
{
	if (ctx_(context_) != NULL) nk_layout_space_begin(ctx_(context_), (enum nk_layout_format) format_, (float) height_, (int) widgetCount_);
}

void Nuklear__LayoutSpacePush_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_)
{
	if (ctx_(context_) != NULL) nk_layout_space_push(ctx_(context_), rectVal_(bounds_));
}

void Nuklear__LayoutSpaceEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_layout_space_end(ctx_(context_));
}

void Nuklear__LayoutSpaceBounds_(Nuklear__Context_ context_, struct Nuklear__Rect_ *bounds_, const OBNC_Td *bounds_td)
{
	(void) bounds_td;
	if (ctx_(context_) != NULL) copyRect_(bounds_, nk_layout_space_bounds(ctx_(context_)));
}

int Nuklear__GroupBegin_(Nuklear__Context_ context_, const char title_[], OBNC_INTEGER title_len, unsigned OBNC_INTEGER flags_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(title_, title_len);
	if (copy_ == NULL) return 0;
	result_ = nk_group_begin(ctx_(context_), copy_, (nk_flags) flags_) ? 1 : 0;
	free(copy_);
	return result_;
}

void Nuklear__GroupEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_group_end(ctx_(context_));
}

static void labelCall_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, unsigned OBNC_INTEGER align_, const struct Nuklear__Color_ *color_, int colored_, int wrap_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) return;
	if (wrap_) {
		if (colored_) nk_label_colored_wrap(ctx_(context_), copy_, colorVal_(color_));
		else nk_label_wrap(ctx_(context_), copy_);
	} else {
		if (colored_) nk_label_colored(ctx_(context_), copy_, (nk_flags) align_, colorVal_(color_));
		else nk_label(ctx_(context_), copy_, (nk_flags) align_);
	}
	free(copy_);
}

void Nuklear__Label_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, unsigned OBNC_INTEGER align_)
{
	labelCall_(context_, text_, text_len, align_, NULL, 0, 0);
}

void Nuklear__LabelColored_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, unsigned OBNC_INTEGER align_, const struct Nuklear__Color_ *color_)
{
	labelCall_(context_, text_, text_len, align_, color_, 1, 0);
}

void Nuklear__LabelWrap_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len)
{
	labelCall_(context_, text_, text_len, 0, NULL, 0, 1);
}

void Nuklear__LabelColoredWrap_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, const struct Nuklear__Color_ *color_)
{
	labelCall_(context_, text_, text_len, 0, color_, 1, 1);
}

void Nuklear__Text_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, unsigned OBNC_INTEGER align_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) return;
	nk_text(ctx_(context_), copy_, (int) strlen(copy_), (nk_flags) align_);
	free(copy_);
}

void Nuklear__TextColored_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, unsigned OBNC_INTEGER align_, const struct Nuklear__Color_ *color_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) return;
	nk_text_colored(ctx_(context_), copy_, (int) strlen(copy_), (nk_flags) align_, colorVal_(color_));
	free(copy_);
}

static int buttonCall_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, int lenArg_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) return 0;
	result_ = lenArg_ ? nk_button_text(ctx_(context_), copy_, (int) strlen(copy_)) : nk_button_label(ctx_(context_), copy_);
	free(copy_);
	return result_ ? 1 : 0;
}

int Nuklear__ButtonLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len)
{
	return buttonCall_(context_, label_, label_len, 0);
}

int Nuklear__ButtonText_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len)
{
	return buttonCall_(context_, text_, text_len, 1);
}

int Nuklear__ButtonColor_(Nuklear__Context_ context_, const struct Nuklear__Color_ *color_)
{
	return ctx_(context_) != NULL && nk_button_color(ctx_(context_), colorVal_(color_)) ? 1 : 0;
}

int Nuklear__ButtonSymbolLabel_(Nuklear__Context_ context_, OBNC_INTEGER symbol_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_button_symbol_label(ctx_(context_), (enum nk_symbol_type) symbol_, copy_, (nk_flags) align_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__CheckboxLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, int *active_)
{
	char *copy_; nk_bool activeValue_; int changed_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(label_, label_len);
	if (copy_ == NULL) return 0;
	activeValue_ = *active_ ? nk_true : nk_false;
	changed_ = nk_checkbox_label(ctx_(context_), copy_, &activeValue_) ? 1 : 0;
	*active_ = activeValue_ ? 1 : 0;
	free(copy_);
	return changed_;
}

int Nuklear__OptionLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, int active_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_option_label(ctx_(context_), copy_, active_ ? nk_true : nk_false) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__SelectableLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_, int *value_)
{
	char *copy_; nk_bool value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(label_, label_len);
	if (copy_ == NULL) return 0;
	value__ = *value_ ? nk_true : nk_false;
	result_ = nk_selectable_label(ctx_(context_), copy_, (nk_flags) align_, &value__) ? 1 : 0;
	*value_ = value__ ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__SliderInt_(Nuklear__Context_ context_, OBNC_INTEGER min_, OBNC_INTEGER *value_, OBNC_INTEGER max_, OBNC_INTEGER step_)
{
	int value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	value__ = (int) *value_;
	result_ = nk_slider_int(ctx_(context_), (int) min_, &value__, (int) max_, (int) step_) ? 1 : 0;
	*value_ = (OBNC_INTEGER) value__;
	return result_;
}

int Nuklear__SliderFloat_(Nuklear__Context_ context_, OBNC_REAL min_, OBNC_REAL *value_, OBNC_REAL max_, OBNC_REAL step_)
{
	float value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	value__ = (float) *value_;
	result_ = nk_slider_float(ctx_(context_), (float) min_, &value__, (float) max_, (float) step_) ? 1 : 0;
	*value_ = (OBNC_REAL) value__;
	return result_;
}

int Nuklear__Progress_(Nuklear__Context_ context_, OBNC_INTEGER *current_, OBNC_INTEGER max_, int modifyable_)
{
	nk_size current__; int result_;
	if (ctx_(context_) == NULL) return 0;
	current__ = (nk_size) *current_;
	result_ = nk_progress(ctx_(context_), &current__, (nk_size) max_, modifyable_ ? nk_true : nk_false) ? 1 : 0;
	*current_ = (OBNC_INTEGER) current__;
	return result_;
}

int Nuklear__PropertyInt_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, OBNC_INTEGER min_, OBNC_INTEGER *value_, OBNC_INTEGER max_, OBNC_INTEGER step_, OBNC_REAL incPerPixel_)
{
	char *copy_; int value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return 0;
	value__ = (int) *value_;
	result_ = nk_property_int(ctx_(context_), copy_, (int) min_, &value__, (int) max_, (int) step_, (float) incPerPixel_) ? 1 : 0;
	*value_ = (OBNC_INTEGER) value__;
	free(copy_);
	return result_;
}

int Nuklear__PropertyFloat_(Nuklear__Context_ context_, const char name_[], OBNC_INTEGER name_len, OBNC_REAL min_, OBNC_REAL *value_, OBNC_REAL max_, OBNC_REAL step_, OBNC_REAL incPerPixel_)
{
	char *copy_; float value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return 0;
	value__ = (float) *value_;
	result_ = nk_property_float(ctx_(context_), copy_, (float) min_, &value__, (float) max_, (float) step_, (float) incPerPixel_) ? 1 : 0;
	*value_ = (OBNC_REAL) value__;
	free(copy_);
	return result_;
}

unsigned OBNC_INTEGER Nuklear__EditString_(Nuklear__Context_ context_, unsigned OBNC_INTEGER flags_, char buffer_[], OBNC_INTEGER buffer_len)
{
	int length_;
	unsigned OBNC_INTEGER result_;

	if (ctx_(context_) == NULL || buffer_len <= 0) {
		return 0;
	}
	length_ = 0;
	while (length_ < (int) buffer_len && buffer_[length_] != '\0') {
		length_++;
	}
	result_ = (unsigned OBNC_INTEGER) nk_edit_string(
		ctx_(context_), (nk_flags) flags_, buffer_, &length_, (int) buffer_len, nk_filter_default);
	if (length_ >= (int) buffer_len) {
		length_ = (int) buffer_len - 1;
	}
	buffer_[length_] = '\0';
	return result_;
}

void Nuklear__EditFocus_(Nuklear__Context_ context_, unsigned OBNC_INTEGER flags_)
{
	if (ctx_(context_) != NULL) nk_edit_focus(ctx_(context_), (nk_flags) flags_);
}

void Nuklear__EditUnfocus_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_edit_unfocus(ctx_(context_));
}

int Nuklear__ComboSeparator_(Nuklear__Context_ context_, const char items_[], OBNC_INTEGER items_len, char separator_, OBNC_INTEGER selected_, OBNC_INTEGER count_, OBNC_INTEGER itemHeight_, OBNC_REAL width_, OBNC_REAL height_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return (int) selected_;
	copy_ = copyOberonString_(items_, items_len);
	if (copy_ == NULL) return (int) selected_;
	result_ = nk_combo_separator(ctx_(context_), copy_, (int) separator_, (int) selected_, (int) count_, (int) itemHeight_, nk_vec2((float) width_, (float) height_));
	free(copy_);
	return result_;
}

int Nuklear__ComboBeginLabel_(Nuklear__Context_ context_, const char selected_[], OBNC_INTEGER selected_len, OBNC_REAL width_, OBNC_REAL height_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(selected_, selected_len);
	if (copy_ == NULL) return 0;
	result_ = nk_combo_begin_label(ctx_(context_), copy_, nk_vec2((float) width_, (float) height_)) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__ComboItemLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_combo_item_label(ctx_(context_), copy_, (nk_flags) align_) ? 1 : 0;
	free(copy_);
	return result_;
}

void Nuklear__ComboEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_combo_end(ctx_(context_));
}

int Nuklear__PopupBegin_(Nuklear__Context_ context_, OBNC_INTEGER popupType_, const char name_[], OBNC_INTEGER name_len, unsigned OBNC_INTEGER flags_, const struct Nuklear__Rect_ *bounds_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL) return 0;
	result_ = nk_popup_begin(ctx_(context_), (enum nk_popup_type) popupType_, copy_, (nk_flags) flags_, rectVal_(bounds_)) ? 1 : 0;
	free(copy_);
	return result_;
}

void Nuklear__PopupClose_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_popup_close(ctx_(context_));
}

void Nuklear__PopupEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_popup_end(ctx_(context_));
}

void Nuklear__MenubarBegin_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_menubar_begin(ctx_(context_));
}

void Nuklear__MenubarEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_menubar_end(ctx_(context_));
}

int Nuklear__MenuBeginLabel_(Nuklear__Context_ context_, const char title_[], OBNC_INTEGER title_len, unsigned OBNC_INTEGER align_, OBNC_REAL width_, OBNC_REAL height_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(title_, title_len);
	if (copy_ == NULL) return 0;
	result_ = nk_menu_begin_label(ctx_(context_), copy_, (nk_flags) align_, nk_vec2((float) width_, (float) height_)) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__MenuItemLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyOberonString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_menu_item_label(ctx_(context_), copy_, (nk_flags) align_) ? 1 : 0;
	free(copy_);
	return result_;
}

void Nuklear__MenuEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_menu_end(ctx_(context_));
}

void Nuklear__Tooltip_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) return;
	nk_tooltip(ctx_(context_), copy_);
	free(copy_);
}

void Nuklear__WidgetBounds_(Nuklear__Context_ context_, struct Nuklear__Rect_ *bounds_, const OBNC_Td *bounds_td)
{
	(void) bounds_td;
	if (ctx_(context_) != NULL) copyRect_(bounds_, nk_widget_bounds(ctx_(context_)));
}

OBNC_REAL Nuklear__WidgetWidth_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) nk_widget_width(ctx_(context_));
}

OBNC_REAL Nuklear__WidgetHeight_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) nk_widget_height(ctx_(context_));
}

int Nuklear__WidgetIsHovered_(Nuklear__Context_ context_)
{
	return ctx_(context_) != NULL && nk_widget_is_hovered(ctx_(context_)) ? 1 : 0;
}

int Nuklear__WidgetIsMouseClicked_(Nuklear__Context_ context_, OBNC_INTEGER button_)
{
	return ctx_(context_) != NULL && nk_widget_is_mouse_clicked(ctx_(context_), (enum nk_buttons) button_) ? 1 : 0;
}

void Nuklear__WidgetDisableBegin_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_widget_disable_begin(ctx_(context_));
}

void Nuklear__WidgetDisableEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_widget_disable_end(ctx_(context_));
}

static struct nk_command_buffer *canvas_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? NULL : nk_window_get_canvas(ctx_(context_));
}

void Nuklear__CanvasFillRect_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_, OBNC_REAL rounding_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_fill_rect(canvas_(context_), rectVal_(bounds_), (float) rounding_, colorVal_(color_));
}

void Nuklear__CanvasStrokeRect_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_, OBNC_REAL rounding_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_stroke_rect(canvas_(context_), rectVal_(bounds_), (float) rounding_, (float) lineThickness_, colorVal_(color_));
}

void Nuklear__CanvasStrokeLine_(Nuklear__Context_ context_, OBNC_REAL x0_, OBNC_REAL y0_, OBNC_REAL x1_, OBNC_REAL y1_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_stroke_line(canvas_(context_), (float) x0_, (float) y0_, (float) x1_, (float) y1_, (float) lineThickness_, colorVal_(color_));
}

void Nuklear__CanvasFillCircle_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_fill_circle(canvas_(context_), rectVal_(bounds_), colorVal_(color_));
}

void Nuklear__CanvasStrokeCircle_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_stroke_circle(canvas_(context_), rectVal_(bounds_), (float) lineThickness_, colorVal_(color_));
}

void Nuklear__CanvasFillTriangle_(Nuklear__Context_ context_, OBNC_REAL x0_, OBNC_REAL y0_, OBNC_REAL x1_, OBNC_REAL y1_, OBNC_REAL x2_, OBNC_REAL y2_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_fill_triangle(canvas_(context_), (float) x0_, (float) y0_, (float) x1_, (float) y1_, (float) x2_, (float) y2_, colorVal_(color_));
}

void Nuklear__CanvasDrawText_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_, const char text_[], OBNC_INTEGER text_len, Nuklear__Font_ font__, const struct Nuklear__Color_ *color_, const struct Nuklear__Color_ *background_)
{
	char *copy_;
	if (canvas_(context_) == NULL || font_(font__) == NULL) return;
	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) return;
	nk_draw_text(canvas_(context_), rectVal_(bounds_), copy_, (int) strlen(copy_), &font_(font__)->handle, colorVal_(color_), colorVal_(background_));
	free(copy_);
}

static struct ContextEntry_ *ensureEntry_(struct nk_context *c_)
{
	struct ContextEntry_ *entry_;
	int i_;

	entry_ = contextEntry_(c_);
	if (entry_ != NULL && !entry_->hasColors) {
		for (i_ = 0; i_ < NK_COLOR_COUNT; i_++) {
			entry_->colors[i_] = nk_default_color_style[i_];
		}
		entry_->hasColors = 1;
	}
	return entry_;
}

static void setTheme_(struct nk_context *c_, int theme_)
{
	struct nk_color table[NK_COLOR_COUNT];
	struct ContextEntry_ *entry_;
	int i_;

	for (i_ = 0; i_ < NK_COLOR_COUNT; i_++) {
		table[i_] = nk_default_color_style[i_];
	}
	if (theme_ == Nuklear__ThemeDark_) {
		table[NK_COLOR_TEXT] = nk_rgba(210, 210, 210, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(57, 67, 71, 215);
		table[NK_COLOR_HEADER] = nk_rgba(51, 51, 56, 220);
		table[NK_COLOR_BORDER] = nk_rgba(46, 46, 46, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(48, 83, 111, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(58, 93, 121, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(63, 98, 126, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(50, 58, 61, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(45, 53, 56, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(48, 83, 111, 255);
		table[NK_COLOR_SELECT] = nk_rgba(57, 67, 61, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(48, 83, 111, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(50, 58, 61, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(48, 83, 111, 245);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(53, 88, 116, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(58, 93, 121, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(50, 58, 61, 255);
		table[NK_COLOR_EDIT] = nk_rgba(50, 58, 61, 225);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(210, 210, 210, 255);
		table[NK_COLOR_COMBO] = nk_rgba(50, 58, 61, 255);
		table[NK_COLOR_CHART] = nk_rgba(50, 58, 61, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(48, 83, 111, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(50, 58, 61, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(48, 83, 111, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(53, 88, 116, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(58, 93, 121, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(48, 83, 111, 255);
	} else if (theme_ == Nuklear__ThemeLight_) {
		table[NK_COLOR_TEXT] = nk_rgba(70, 70, 70, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(175, 175, 175, 255);
		table[NK_COLOR_HEADER] = nk_rgba(175, 175, 175, 255);
		table[NK_COLOR_BORDER] = nk_rgba(0, 0, 0, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(185, 185, 185, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(170, 170, 170, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(160, 160, 160, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(150, 150, 150, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(120, 120, 120, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(175, 175, 175, 255);
		table[NK_COLOR_SELECT] = nk_rgba(190, 190, 190, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(175, 175, 175, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(190, 190, 190, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(80, 80, 80, 255);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(70, 70, 70, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(60, 60, 60, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(175, 175, 175, 255);
		table[NK_COLOR_EDIT] = nk_rgba(150, 150, 150, 255);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(0, 0, 0, 255);
		table[NK_COLOR_COMBO] = nk_rgba(175, 175, 175, 255);
		table[NK_COLOR_CHART] = nk_rgba(160, 160, 160, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(45, 45, 45, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(180, 180, 180, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(140, 140, 140, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(150, 150, 150, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(160, 160, 160, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(180, 180, 180, 255);
	}
	nk_style_from_table(c_, table);
	entry_ = ensureEntry_(c_);
	if (entry_ != NULL) {
		for (i_ = 0; i_ < NK_COLOR_COUNT; i_++) {
			entry_->colors[i_] = table[i_];
		}
		entry_->hasColors = 1;
	}
}

void Nuklear__StyleDefault_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) setTheme_(ctx_(context_), Nuklear__ThemeDefault_);
}

void Nuklear__StyleSetTheme_(Nuklear__Context_ context_, OBNC_INTEGER theme_)
{
	if (ctx_(context_) != NULL) setTheme_(ctx_(context_), (int) theme_);
}

void Nuklear__StyleSetColor_(Nuklear__Context_ context_, OBNC_INTEGER colorIndex_, const struct Nuklear__Color_ *value_)
{
	struct ContextEntry_ *entry_;
	if (ctx_(context_) == NULL || colorIndex_ < 0 || colorIndex_ >= NK_COLOR_COUNT) return;
	entry_ = ensureEntry_(ctx_(context_));
	if (entry_ == NULL) return;
	entry_->colors[colorIndex_] = colorVal_(value_);
	nk_style_from_table(ctx_(context_), entry_->colors);
}

void Nuklear__StyleSetFont_(Nuklear__Context_ context_, Nuklear__Font_ font__)
{
	if (ctx_(context_) != NULL && font_(font__) != NULL) {
		nk_style_set_font(ctx_(context_), &font_(font__)->handle);
	}
}

int Nuklear__StylePushFont_(Nuklear__Context_ context_, Nuklear__Font_ font__)
{
	return ctx_(context_) != NULL && font_(font__) != NULL &&
	       nk_style_push_font(ctx_(context_), &font_(font__)->handle) ? 1 : 0;
}

int Nuklear__StylePopFont_(Nuklear__Context_ context_)
{
	return ctx_(context_) != NULL && nk_style_pop_font(ctx_(context_)) ? 1 : 0;
}

int Nuklear__StylePushColor_(Nuklear__Context_ context_, OBNC_INTEGER colorIndex_, const struct Nuklear__Color_ *value_)
{
	struct ContextEntry_ *entry_;
	if (ctx_(context_) == NULL || colorIndex_ < 0 || colorIndex_ >= NK_COLOR_COUNT) return 0;
	entry_ = ensureEntry_(ctx_(context_));
	if (entry_ == NULL) return 0;
	if (! nk_style_push_color(ctx_(context_), &entry_->colors[colorIndex_], colorVal_(value_))) {
		return 0;
	}
	nk_style_from_table(ctx_(context_), entry_->colors);
	return 1;
}

int Nuklear__StylePopColor_(Nuklear__Context_ context_)
{
	struct ContextEntry_ *entry_;
	if (ctx_(context_) == NULL) return 0;
	entry_ = ensureEntry_(ctx_(context_));
	if (entry_ == NULL) return 0;
	if (! nk_style_pop_color(ctx_(context_))) {
		return 0;
	}
	nk_style_from_table(ctx_(context_), entry_->colors);
	return 1;
}

void Nuklear__StyleShowCursor_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_style_show_cursor(ctx_(context_));
}

void Nuklear__StyleHideCursor_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_style_hide_cursor(ctx_(context_));
}

OBNC_REAL Nuklear__MeasureText_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len)
{
	char *copy_;
	float width_;
	if (ctx_(context_) == NULL || ctx_(context_)->style.font == NULL) return 0.0;
	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) return 0.0;
	width_ = ctx_(context_)->style.font->width(
		ctx_(context_)->style.font->userdata,
		ctx_(context_)->style.font->height,
		copy_, (int) strlen(copy_));
	free(copy_);
	return (OBNC_REAL) width_;
}

static struct nk_font_config makeFontConfig_(OBNC_REAL height_, OBNC_INTEGER glyphKind_)
{
	struct nk_font_config cfg_;
	cfg_ = nk_font_config((float) height_);
	cfg_.range = glyphRangesVal_(glyphKind_);
	return cfg_;
}

Nuklear__Font_ Nuklear__AtlasAddDefault_(Nuklear__Atlas_ atlas__, OBNC_REAL height_, OBNC_INTEGER glyphKind_)
{
	struct nk_font *f_;
	struct nk_font_config cfg_;
	if (atlas_(atlas__) == NULL) return NULL;
	cfg_ = makeFontConfig_(height_, glyphKind_);
	f_ = nk_font_atlas_add_default(atlas_(atlas__), (float) height_, &cfg_);
	return f_ == NULL ? NULL : NuklearFontFromRaw(f_);
}

Nuklear__Font_ Nuklear__AtlasAddFromFile_(Nuklear__Atlas_ atlas__, const char path_[], OBNC_INTEGER path_len, OBNC_REAL height_, OBNC_INTEGER glyphKind_)
{
	char *copy_;
	struct nk_font *f_;
	struct nk_font_config cfg_;
	if (atlas_(atlas__) == NULL) return NULL;
	copy_ = copyOberonString_(path_, path_len);
	if (copy_ == NULL) return NULL;
	cfg_ = makeFontConfig_(height_, glyphKind_);
	f_ = nk_font_atlas_add_from_file(atlas_(atlas__), copy_, (float) height_, &cfg_);
	free(copy_);
	return f_ == NULL ? NULL : NuklearFontFromRaw(f_);
}

Nuklear__Font_ Nuklear__AtlasAddFromMemory_(Nuklear__Atlas_ atlas__, char data_[], OBNC_INTEGER data_len, OBNC_INTEGER length_, OBNC_REAL height_, OBNC_INTEGER glyphKind_)
{
	struct nk_font *f_;
	struct nk_font_config cfg_;
	OBNC_INTEGER usable_;
	if (atlas_(atlas__) == NULL || length_ <= 0) return NULL;
	usable_ = length_;
	if (usable_ > data_len) usable_ = data_len;
	cfg_ = makeFontConfig_(height_, glyphKind_);
	f_ = nk_font_atlas_add_from_memory(atlas_(atlas__), data_, (nk_size) usable_, (float) height_, &cfg_);
	return f_ == NULL ? NULL : NuklearFontFromRaw(f_);
}

OBNC_REAL Nuklear__FontHeight_(Nuklear__Font_ font__)
{
	return font_(font__) == NULL ? 0.0 : (OBNC_REAL) font_(font__)->handle.height;
}

void NuklearRenderFrame(Nuklear__Context_ context_, OBNC_INTEGER antiAliasing_)
{
	if (ctx_(context_) != NULL) {
		nk_sdl_render(ctx_(context_), (enum nk_anti_aliasing) antiAliasing_);
	}
}

void NuklearGetMemoryMetrics(Nuklear__Context_ context_, Nuklear__Metrics_ *metrics_)
{
	struct nk_memory_status status_;

	if (ctx_(context_) == NULL || metrics_ == NULL) {
		return;
	}
	nk_buffer_info(&status_, &ctx_(context_)->memory);
	metrics_->allocated_ = (OBNC_INTEGER) status_.allocated;
	metrics_->needed_ = (OBNC_INTEGER) status_.needed;
	metrics_->calls_ = (OBNC_INTEGER) status_.calls;
}
