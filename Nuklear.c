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

const int Nuklear__ColorF_id;
const int *const Nuklear__ColorF_ids[1] = {&Nuklear__ColorF_id};
const OBNC_Td Nuklear__ColorF_td = {Nuklear__ColorF_ids, 1};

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

void Nuklear__GroupEndBounds_(Nuklear__Context_ context_, struct Nuklear__Rect_ *bounds_, const OBNC_Td *bounds_td)
{
	struct nk_context *native_;
	struct nk_window *window_;
	struct nk_panel *panel_;
	struct nk_rect groupBounds_;
	struct nk_vec2 padding_;

	(void) bounds_td;
	if (bounds_ == NULL) {
		return;
	}
	copyRect_(bounds_, nk_rect(0, 0, 0, 0));
	native_ = ctx_(context_);
	if (native_ == NULL) {
		return;
	}
	window_ = native_->current;
	if (window_ == NULL || window_->layout == NULL) {
		return;
	}
	panel_ = window_->layout;
	if (panel_->parent == NULL) {
		return;
	}
	groupBounds_ = panel_->bounds;
	padding_ = nk_panel_get_padding(&native_->style, NK_PANEL_GROUP);
	groupBounds_.x -= padding_.x;
	groupBounds_.y -= (panel_->header_height + panel_->menu.h);
	groupBounds_.w += 2.0f * padding_.x;
	groupBounds_.h += panel_->header_height + panel_->menu.h;
	if (panel_->flags & NK_WINDOW_BORDER) {
		groupBounds_.x -= panel_->border;
		groupBounds_.y -= panel_->border;
		groupBounds_.w += 2.0f * panel_->border;
		groupBounds_.h += 2.0f * panel_->border;
	}
	if (!(panel_->flags & NK_WINDOW_NO_SCROLLBAR)) {
		groupBounds_.w += native_->style.window.scrollbar_size.x;
		groupBounds_.h += native_->style.window.scrollbar_size.y;
	}
	copyRect_(bounds_, groupBounds_);
	nk_group_end(native_);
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
	if (theme_ == Nuklear__ThemeWhite_) {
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
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(255, 0, 0, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(180, 180, 180, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(140, 140, 140, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(150, 150, 150, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(160, 160, 160, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(180, 180, 180, 255);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
		table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];
	} else if (theme_ == Nuklear__ThemeRed_) {
		table[NK_COLOR_TEXT] = nk_rgba(190, 190, 190, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(30, 33, 40, 215);
		table[NK_COLOR_HEADER] = nk_rgba(181, 45, 69, 220);
		table[NK_COLOR_BORDER] = nk_rgba(51, 55, 67, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(181, 45, 69, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(190, 50, 70, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(195, 55, 75, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(51, 55, 67, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(45, 60, 60, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(181, 45, 69, 255);
		table[NK_COLOR_SELECT] = nk_rgba(51, 55, 67, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(181, 45, 69, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(51, 55, 67, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(181, 45, 69, 255);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(186, 50, 74, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(191, 55, 79, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(51, 55, 67, 255);
		table[NK_COLOR_EDIT] = nk_rgba(51, 55, 67, 225);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(190, 190, 190, 255);
		table[NK_COLOR_COMBO] = nk_rgba(51, 55, 67, 255);
		table[NK_COLOR_CHART] = nk_rgba(51, 55, 67, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(170, 40, 60, 255);
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(255, 0, 0, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(30, 33, 40, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(64, 84, 95, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(70, 90, 100, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(75, 95, 105, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(181, 45, 69, 220);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
		table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];
	} else if (theme_ == Nuklear__ThemeBlue_) {
		table[NK_COLOR_TEXT] = nk_rgba(20, 20, 20, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(202, 212, 214, 215);
		table[NK_COLOR_HEADER] = nk_rgba(137, 182, 224, 220);
		table[NK_COLOR_BORDER] = nk_rgba(140, 159, 173, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(137, 182, 224, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(142, 187, 229, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(147, 192, 234, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(177, 210, 210, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(182, 215, 215, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(137, 182, 224, 255);
		table[NK_COLOR_SELECT] = nk_rgba(177, 210, 210, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(137, 182, 224, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(177, 210, 210, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(137, 182, 224, 245);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(142, 188, 230, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(147, 193, 235, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(177, 210, 210, 255);
		table[NK_COLOR_EDIT] = nk_rgba(177, 210, 210, 225);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(20, 20, 20, 255);
		table[NK_COLOR_COMBO] = nk_rgba(177, 210, 210, 255);
		table[NK_COLOR_CHART] = nk_rgba(177, 210, 210, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(137, 182, 224, 255);
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(255, 0, 0, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(200, 208, 208, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(137, 182, 224, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(142, 188, 230, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(147, 193, 235, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(137, 182, 224, 220);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
		table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];
	} else if (theme_ == Nuklear__ThemeDark_) {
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
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
		table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];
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
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = table[NK_COLOR_SLIDER_CURSOR];
		table[NK_COLOR_KNOB_CURSOR_HOVER] = table[NK_COLOR_SLIDER_CURSOR_HOVER];
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = table[NK_COLOR_SLIDER_CURSOR_ACTIVE];
	} else if (theme_ == Nuklear__ThemeDracula_) {
		table[NK_COLOR_TEXT] = nk_rgba(248, 248, 242, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(40, 42, 54, 255);
		table[NK_COLOR_HEADER] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_BORDER] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(80, 83, 105, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(95, 98, 120, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(80, 83, 105, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_SELECT] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(95, 98, 120, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_EDIT] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_COMBO] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_CHART] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(255, 85, 85, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(95, 98, 120, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(68, 71, 90, 255);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_KNOB_CURSOR_HOVER] = nk_rgba(189, 147, 249, 255);
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = nk_rgba(189, 147, 249, 255);
	} else if (theme_ == Nuklear__ThemeCatppuccinLatte_) {
		table[NK_COLOR_TEXT] = nk_rgba(76, 79, 105, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(239, 241, 245, 255);
		table[NK_COLOR_HEADER] = nk_rgba(230, 233, 239, 255);
		table[NK_COLOR_BORDER] = nk_rgba(230, 233, 239, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(172, 176, 190, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(156, 160, 176, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(188, 192, 204, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(172, 176, 190, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(223, 142, 29, 255);
		table[NK_COLOR_SELECT] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(156, 160, 176, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(188, 192, 204, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(23, 146, 153, 255);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(23, 146, 153, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(23, 146, 153, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_EDIT] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(136, 57, 239, 255);
		table[NK_COLOR_COMBO] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_CHART] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(23, 146, 153, 255);
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(136, 57, 239, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(156, 160, 176, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(136, 57, 239, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(136, 57, 239, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(204, 208, 218, 255);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = nk_rgba(234, 118, 203, 255);
		table[NK_COLOR_KNOB_CURSOR_HOVER] = nk_rgba(234, 118, 203, 255);
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = nk_rgba(234, 118, 203, 255);
	} else if (theme_ == Nuklear__ThemeCatppuccinFrappe_) {
		table[NK_COLOR_TEXT] = nk_rgba(198, 208, 245, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(48, 52, 70, 255);
		table[NK_COLOR_HEADER] = nk_rgba(41, 44, 60, 255);
		table[NK_COLOR_BORDER] = nk_rgba(41, 44, 60, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(131, 139, 167, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(115, 121, 148, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(98, 104, 128, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(148, 156, 187, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(244, 184, 228, 255);
		table[NK_COLOR_SELECT] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(115, 121, 148, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(81, 87, 109, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(166, 209, 137, 255);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(166, 209, 137, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(166, 209, 137, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_EDIT] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(244, 184, 228, 255);
		table[NK_COLOR_COMBO] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_CHART] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(186, 187, 241, 255);
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(244, 184, 228, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(115, 121, 148, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(186, 187, 241, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(186, 187, 241, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(65, 69, 89, 255);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = nk_rgba(244, 184, 228, 255);
		table[NK_COLOR_KNOB_CURSOR_HOVER] = nk_rgba(244, 184, 228, 255);
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = nk_rgba(244, 184, 228, 255);
	} else if (theme_ == Nuklear__ThemeCatppuccinMacchiato_) {
		table[NK_COLOR_TEXT] = nk_rgba(202, 211, 245, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(36, 39, 58, 255);
		table[NK_COLOR_HEADER] = nk_rgba(30, 32, 48, 255);
		table[NK_COLOR_BORDER] = nk_rgba(30, 32, 48, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(128, 135, 162, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(110, 115, 141, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(91, 96, 120, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(147, 154, 183, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(245, 189, 230, 255);
		table[NK_COLOR_SELECT] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(110, 115, 141, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(73, 77, 100, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(166, 218, 149, 255);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(166, 218, 149, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(166, 218, 149, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_EDIT] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(245, 189, 230, 255);
		table[NK_COLOR_COMBO] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_CHART] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(183, 189, 248, 255);
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(245, 189, 230, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(110, 115, 141, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(183, 189, 248, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(183, 189, 248, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(54, 58, 79, 255);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = nk_rgba(245, 189, 230, 255);
		table[NK_COLOR_KNOB_CURSOR_HOVER] = nk_rgba(245, 189, 230, 255);
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = nk_rgba(245, 189, 230, 255);
	} else if (theme_ == Nuklear__ThemeCatppuccinMocha_) {
		table[NK_COLOR_TEXT] = nk_rgba(205, 214, 244, 255);
		table[NK_COLOR_WINDOW] = nk_rgba(30, 30, 46, 255);
		table[NK_COLOR_HEADER] = nk_rgba(24, 24, 37, 255);
		table[NK_COLOR_BORDER] = nk_rgba(24, 24, 37, 255);
		table[NK_COLOR_BUTTON] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_BUTTON_HOVER] = nk_rgba(127, 132, 156, 255);
		table[NK_COLOR_BUTTON_ACTIVE] = nk_rgba(108, 112, 134, 255);
		table[NK_COLOR_TOGGLE] = nk_rgba(88, 91, 112, 255);
		table[NK_COLOR_TOGGLE_HOVER] = nk_rgba(147, 153, 178, 255);
		table[NK_COLOR_TOGGLE_CURSOR] = nk_rgba(180, 190, 254, 255);
		table[NK_COLOR_SELECT] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_SELECT_ACTIVE] = nk_rgba(108, 112, 134, 255);
		table[NK_COLOR_SLIDER] = nk_rgba(69, 71, 90, 255);
		table[NK_COLOR_SLIDER_CURSOR] = nk_rgba(166, 227, 161, 255);
		table[NK_COLOR_SLIDER_CURSOR_HOVER] = nk_rgba(166, 227, 161, 255);
		table[NK_COLOR_SLIDER_CURSOR_ACTIVE] = nk_rgba(166, 227, 161, 255);
		table[NK_COLOR_PROPERTY] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_EDIT] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_EDIT_CURSOR] = nk_rgba(180, 190, 254, 255);
		table[NK_COLOR_COMBO] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_CHART] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_CHART_COLOR] = nk_rgba(180, 190, 254, 255);
		table[NK_COLOR_CHART_COLOR_HIGHLIGHT] = nk_rgba(245, 194, 231, 255);
		table[NK_COLOR_SCROLLBAR] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR] = nk_rgba(108, 112, 134, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_HOVER] = nk_rgba(180, 190, 254, 255);
		table[NK_COLOR_SCROLLBAR_CURSOR_ACTIVE] = nk_rgba(245, 194, 231, 255);
		table[NK_COLOR_TAB_HEADER] = nk_rgba(49, 50, 68, 255);
		table[NK_COLOR_KNOB] = table[NK_COLOR_SLIDER];
		table[NK_COLOR_KNOB_CURSOR] = nk_rgba(245, 194, 231, 255);
		table[NK_COLOR_KNOB_CURSOR_HOVER] = nk_rgba(245, 194, 231, 255);
		table[NK_COLOR_KNOB_CURSOR_ACTIVE] = nk_rgba(245, 194, 231, 255);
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

/* ---- Extended demo API ---- */

static nk_bool boolVal_(int value_)
{
	return value_ ? nk_true : nk_false;
}

static char *copyString_(const char text_[], OBNC_INTEGER text_len)
{
	return copyOberonString_(text_, text_len);
}

void Nuklear__InputButtonBehavior_(Nuklear__Context_ context_, OBNC_INTEGER behavior_)
{
	if (ctx_(context_) != NULL) nk_button_set_behavior(ctx_(context_), (enum nk_button_behavior) behavior_);
}

int Nuklear__CheckboxFlagsLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER *flags_, unsigned OBNC_INTEGER mask_)
{
	char *copy_; nk_flags value_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	value_ = (nk_flags) *flags_;
	result_ = nk_checkbox_flags_label(ctx_(context_), copy_, &value_, (nk_flags) mask_) ? 1 : 0;
	*flags_ = (unsigned OBNC_INTEGER) value_;
	free(copy_);
	return result_;
}

int Nuklear__CheckboxLabelAlign_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, int *active_, unsigned OBNC_INTEGER widgetAlign_, unsigned OBNC_INTEGER textAlign_)
{
	char *copy_; nk_bool value_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	value_ = boolVal_(*active_);
	result_ = nk_checkbox_label_align(ctx_(context_), copy_, &value_, (nk_flags) widgetAlign_, (nk_flags) textAlign_) ? 1 : 0;
	*active_ = value_ ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__OptionLabelAlign_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, int active_, unsigned OBNC_INTEGER widgetAlign_, unsigned OBNC_INTEGER textAlign_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_option_label_align(ctx_(context_), copy_, boolVal_(active_), (nk_flags) widgetAlign_, (nk_flags) textAlign_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__SelectableSymbolLabel_(Nuklear__Context_ context_, OBNC_INTEGER symbol_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_, int *value_)
{
	char *copy_; nk_bool value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	value__ = boolVal_(*value_);
	result_ = nk_selectable_symbol_label(ctx_(context_), (enum nk_symbol_type) symbol_, copy_, (nk_flags) align_, &value__) ? 1 : 0;
	*value_ = value__ ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__LinkLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_link_label(ctx_(context_), copy_, (nk_flags) align_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__LinkLabelHoverUnderline_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_link_label_hover_underline(ctx_(context_), copy_, (nk_flags) align_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__LinkLabelNoUnderline_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_link_label_no_underline(ctx_(context_), copy_, (nk_flags) align_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__LinkLabelColored_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_, const struct Nuklear__Color_ *color_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_link_label_colored(ctx_(context_), copy_, (nk_flags) align_, colorVal_(color_)) ? 1 : 0;
	free(copy_);
	return result_;
}

OBNC_INTEGER Nuklear__SlideInt_(Nuklear__Context_ context_, OBNC_INTEGER min_, OBNC_INTEGER value_, OBNC_INTEGER max_, OBNC_INTEGER step_)
{
	if (ctx_(context_) == NULL) return (OBNC_INTEGER) value_;
	return (OBNC_INTEGER) nk_slide_int(ctx_(context_), (int) min_, (int) value_, (int) max_, (int) step_);
}

int Nuklear__KnobInt_(Nuklear__Context_ context_, OBNC_INTEGER min_, OBNC_INTEGER *value_, OBNC_INTEGER max_, OBNC_INTEGER step_, OBNC_INTEGER zeroDir_, OBNC_REAL deadZone_)
{
	int value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	value__ = (int) *value_;
	result_ = nk_knob_int(ctx_(context_), (int) min_, &value__, (int) max_, (int) step_, (enum nk_heading) zeroDir_, (float) deadZone_) ? 1 : 0;
	*value_ = (OBNC_INTEGER) value__;
	return result_;
}

int Nuklear__KnobFloat_(Nuklear__Context_ context_, OBNC_REAL min_, OBNC_REAL *value_, OBNC_REAL max_, OBNC_REAL step_, OBNC_INTEGER zeroDir_, OBNC_REAL deadZone_)
{
	float value__; int result_;
	if (ctx_(context_) == NULL) return 0;
	value__ = (float) *value_;
	result_ = nk_knob_float(ctx_(context_), (float) min_, &value__, (float) max_, (float) step_, (enum nk_heading) zeroDir_, (float) deadZone_) ? 1 : 0;
	*value_ = (OBNC_REAL) value__;
	return result_;
}

void Nuklear__Spacing_(Nuklear__Context_ context_, OBNC_INTEGER columns_)
{
	if (ctx_(context_) != NULL) nk_spacing(ctx_(context_), (int) columns_);
}

void Nuklear__RuleHorizontal_(Nuklear__Context_ context_, const struct Nuklear__Color_ *color_, int rounding_)
{
	if (ctx_(context_) != NULL) nk_rule_horizontal(ctx_(context_), colorVal_(color_), boolVal_(rounding_));
}

OBNC_INTEGER Nuklear__Widget_(Nuklear__Context_ context_, struct Nuklear__Rect_ *bounds_, const OBNC_Td *bounds_td)
{
	enum nk_widget_layout_states state_;
	struct nk_rect value_;
	(void) bounds_td;
	if (ctx_(context_) == NULL || bounds_ == NULL) return 0;
	value_ = rectVal_(bounds_);
	state_ = nk_widget(&value_, ctx_(context_));
	copyRect_(bounds_, value_);
	return (OBNC_INTEGER) state_;
}

/* Trees */
int Nuklear__TreePush_(Nuklear__Context_ context_, OBNC_INTEGER treeType_, const char title_[], OBNC_INTEGER title_len, int state_, OBNC_INTEGER id_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(title_, title_len);
	if (copy_ == NULL) return 0;
	result_ = nk_tree_push_hashed(ctx_(context_), (enum nk_tree_type) treeType_, copy_, boolVal_(state_), NULL, 0, (int) id_) ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__TreeStatePush_(Nuklear__Context_ context_, OBNC_INTEGER treeType_, const char title_[], OBNC_INTEGER title_len, int *state_)
{
	char *copy_; enum nk_collapse_states value_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(title_, title_len);
	if (copy_ == NULL) return 0;
	value_ = *state_ ? NK_MAXIMIZED : NK_MINIMIZED;
	result_ = nk_tree_state_push(ctx_(context_), (enum nk_tree_type) treeType_, copy_, &value_) ? 1 : 0;
	*state_ = value_ == NK_MAXIMIZED ? 1 : 0;
	free(copy_);
	return result_;
}

int Nuklear__TreeElementPush_(Nuklear__Context_ context_, OBNC_INTEGER treeType_, const char title_[], OBNC_INTEGER title_len, int state_, int *selected_, OBNC_INTEGER id_)
{
	char *copy_; nk_bool selected__; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(title_, title_len);
	if (copy_ == NULL) return 0;
	selected__ = boolVal_(*selected_);
	result_ = nk_tree_element_push_hashed(ctx_(context_), (enum nk_tree_type) treeType_, copy_, boolVal_(state_), &selected__, NULL, 0, (int) id_) ? 1 : 0;
	*selected_ = selected__ ? 1 : 0;
	free(copy_);
	return result_;
}

void Nuklear__TreePop_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_tree_pop(ctx_(context_));
}

void Nuklear__TreeElementPop_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_tree_element_pop(ctx_(context_));
}

/* Charts */
int Nuklear__ChartBegin_(Nuklear__Context_ context_, OBNC_INTEGER chartType_, OBNC_INTEGER num_, OBNC_REAL min_, OBNC_REAL max_)
{
	return ctx_(context_) != NULL && nk_chart_begin(ctx_(context_), (enum nk_chart_type) chartType_, (int) num_, (float) min_, (float) max_) ? 1 : 0;
}

int Nuklear__ChartBeginColored_(Nuklear__Context_ context_, OBNC_INTEGER chartType_, const struct Nuklear__Color_ *color_, const struct Nuklear__Color_ *active_, OBNC_INTEGER num_, OBNC_REAL min_, OBNC_REAL max_)
{
	return ctx_(context_) != NULL && nk_chart_begin_colored(ctx_(context_), (enum nk_chart_type) chartType_, colorVal_(color_), colorVal_(active_), (int) num_, (float) min_, (float) max_) ? 1 : 0;
}

void Nuklear__ChartAddSlot_(Nuklear__Context_ context_, OBNC_INTEGER chartType_, OBNC_INTEGER count_, OBNC_REAL min_, OBNC_REAL max_)
{
	if (ctx_(context_) != NULL) nk_chart_add_slot(ctx_(context_), (enum nk_chart_type) chartType_, (int) count_, (float) min_, (float) max_);
}

void Nuklear__ChartAddSlotColored_(Nuklear__Context_ context_, OBNC_INTEGER chartType_, const struct Nuklear__Color_ *color_, const struct Nuklear__Color_ *active_, OBNC_INTEGER count_, OBNC_REAL min_, OBNC_REAL max_)
{
	if (ctx_(context_) != NULL) nk_chart_add_slot_colored(ctx_(context_), (enum nk_chart_type) chartType_, colorVal_(color_), colorVal_(active_), (int) count_, (float) min_, (float) max_);
}

unsigned OBNC_INTEGER Nuklear__ChartPush_(Nuklear__Context_ context_, OBNC_REAL value_)
{
	return ctx_(context_) == NULL ? 0u : (unsigned OBNC_INTEGER) nk_chart_push(ctx_(context_), (float) value_);
}

unsigned OBNC_INTEGER Nuklear__ChartPushSlot_(Nuklear__Context_ context_, OBNC_REAL value_, OBNC_INTEGER slot_)
{
	return ctx_(context_) == NULL ? 0u : (unsigned OBNC_INTEGER) nk_chart_push_slot(ctx_(context_), (float) value_, (int) slot_);
}

void Nuklear__ChartEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_chart_end(ctx_(context_));
}

/* Combos */
int Nuklear__ComboBeginColor_(Nuklear__Context_ context_, const struct Nuklear__Color_ *color_, OBNC_REAL width_, OBNC_REAL height_)
{
	return ctx_(context_) != NULL && nk_combo_begin_color(ctx_(context_), colorVal_(color_), nk_vec2((float) width_, (float) height_)) ? 1 : 0;
}

void Nuklear__ComboClose_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_combo_close(ctx_(context_));
}

/* Contextual menus */
int Nuklear__ContextualBegin_(Nuklear__Context_ context_, unsigned OBNC_INTEGER flags_, OBNC_REAL width_, OBNC_REAL height_, const struct Nuklear__Rect_ *trigger_)
{
	return ctx_(context_) != NULL && nk_contextual_begin(ctx_(context_), (nk_flags) flags_, nk_vec2((float) width_, (float) height_), rectVal_(trigger_)) ? 1 : 0;
}

int Nuklear__ContextualItemLabel_(Nuklear__Context_ context_, const char label_[], OBNC_INTEGER label_len, unsigned OBNC_INTEGER align_)
{
	char *copy_; int result_;
	if (ctx_(context_) == NULL) return 0;
	copy_ = copyString_(label_, label_len);
	if (copy_ == NULL) return 0;
	result_ = nk_contextual_item_label(ctx_(context_), copy_, (nk_flags) align_) ? 1 : 0;
	free(copy_);
	return result_;
}

void Nuklear__ContextualEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_contextual_end(ctx_(context_));
}

/* Tooltips */
void Nuklear__TooltipOffset_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER position_, const struct Nuklear__Vec2_ *offset_)
{
	char *copy_;
	if (ctx_(context_) == NULL) return;
	copy_ = copyString_(text_, text_len);
	if (copy_ == NULL) return;
	nk_tooltip_offset(ctx_(context_), copy_, (enum nk_tooltip_pos) position_, vec2Val_(offset_));
	free(copy_);
}

int Nuklear__InputIsMouseHoveringRect_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_)
{
	return ctx_(context_) != NULL && nk_input_is_mouse_hovering_rect(&ctx_(context_)->input, rectVal_(bounds_)) ? 1 : 0;
}

int Nuklear__InputIsMousePrevHoveringRect_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_)
{
	return ctx_(context_) != NULL && nk_input_is_mouse_prev_hovering_rect(&ctx_(context_)->input, rectVal_(bounds_)) ? 1 : 0;
}

int Nuklear__InputIsMouseDown_(Nuklear__Context_ context_, OBNC_INTEGER button_)
{
	return ctx_(context_) != NULL && nk_input_is_mouse_down(&ctx_(context_)->input, (enum nk_buttons) button_) ? 1 : 0;
}

int Nuklear__InputIsMousePressed_(Nuklear__Context_ context_, OBNC_INTEGER button_)
{
	return ctx_(context_) != NULL && nk_input_is_mouse_pressed(&ctx_(context_)->input, (enum nk_buttons) button_) ? 1 : 0;
}

int Nuklear__InputIsMouseReleased_(Nuklear__Context_ context_, OBNC_INTEGER button_)
{
	return ctx_(context_) != NULL && nk_input_is_mouse_released(&ctx_(context_)->input, (enum nk_buttons) button_) ? 1 : 0;
}

int Nuklear__InputHasMouseClickDownInRect_(Nuklear__Context_ context_, OBNC_INTEGER button_, const struct Nuklear__Rect_ *bounds_, int down_)
{
	return ctx_(context_) != NULL && nk_input_has_mouse_click_down_in_rect(&ctx_(context_)->input, (enum nk_buttons) button_, rectVal_(bounds_), boolVal_(down_)) ? 1 : 0;
}

int Nuklear__InputMouseClicked_(Nuklear__Context_ context_, OBNC_INTEGER button_, const struct Nuklear__Rect_ *bounds_)
{
	return ctx_(context_) != NULL && nk_input_mouse_clicked(&ctx_(context_)->input, (enum nk_buttons) button_, rectVal_(bounds_)) ? 1 : 0;
}

int Nuklear__InputIsMouseHoveringStillDelayRect_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *bounds_, OBNC_REAL *timer_, OBNC_REAL delay_)
{
	float timer__; int result_;
	if (ctx_(context_) == NULL) return 0;
	timer__ = (float) *timer_;
	result_ = nk_input_is_mouse_hovering_still_delay_rect(ctx_(context_), rectVal_(bounds_), &timer__, (float) delay_) ? 1 : 0;
	*timer_ = (OBNC_REAL) timer__;
	return result_;
}

void Nuklear__TooltipDelay_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, const struct Nuklear__Rect_ *bounds_, OBNC_REAL *timer_)
{
	char *copy_; float timer__;
	if (ctx_(context_) == NULL) return;
	copy_ = copyString_(text_, text_len);
	if (copy_ == NULL) return;
	timer__ = (float) *timer_;
	nk_do_tooltip_delay(ctx_(context_), copy_, rectVal_(bounds_), &timer__);
	*timer_ = (OBNC_REAL) timer__;
	free(copy_);
}

void Nuklear__TooltipDelayClicked_(Nuklear__Context_ context_, const char text_[], OBNC_INTEGER text_len, const struct Nuklear__Rect_ *bounds_, OBNC_REAL *timer_, int *clicked_)
{
	char *copy_; float timer__; nk_bool clicked__;
	if (ctx_(context_) == NULL) return;
	copy_ = copyString_(text_, text_len);
	if (copy_ == NULL) return;
	timer__ = (float) *timer_;
	clicked__ = boolVal_(*clicked_);
	nk_do_tooltip_delay_clicked(ctx_(context_), copy_, rectVal_(bounds_), &timer__, &clicked__);
	*timer_ = (OBNC_REAL) timer__;
	*clicked_ = clicked__ ? 1 : 0;
	free(copy_);
}

/* Layout helpers */
void Nuklear__LayoutRow_(Nuklear__Context_ context_, OBNC_INTEGER format_, OBNC_REAL height_, OBNC_INTEGER cols_, OBNC_REAL ratio_[], OBNC_INTEGER ratio_len)
{
	float values_[32]; int i_, count_;
	if (ctx_(context_) == NULL) return;
	count_ = (int) ratio_len;
	if (count_ > cols_) count_ = (int) cols_;
	if (count_ > 32) count_ = 32;
	for (i_ = 0; i_ < count_; i_++) values_[i_] = (float) ratio_[i_];
	nk_layout_row(ctx_(context_), (enum nk_layout_format) format_, (float) height_, (int) cols_, values_);
}

void Nuklear__LayoutRowTemplateBegin_(Nuklear__Context_ context_, OBNC_REAL height_)
{
	if (ctx_(context_) != NULL) nk_layout_row_template_begin(ctx_(context_), (float) height_);
}

void Nuklear__LayoutRowTemplatePushDynamic_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_layout_row_template_push_dynamic(ctx_(context_));
}

void Nuklear__LayoutRowTemplatePushVariable_(Nuklear__Context_ context_, OBNC_REAL minWidth_)
{
	if (ctx_(context_) != NULL) nk_layout_row_template_push_variable(ctx_(context_), (float) minWidth_);
}

void Nuklear__LayoutRowTemplatePushStatic_(Nuklear__Context_ context_, OBNC_REAL width_)
{
	if (ctx_(context_) != NULL) nk_layout_row_template_push_static(ctx_(context_), (float) width_);
}

void Nuklear__LayoutRowTemplateEnd_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_layout_row_template_end(ctx_(context_));
}

void Nuklear__LayoutSpaceToScreen_(Nuklear__Context_ context_, const struct Nuklear__Vec2_ *in_, struct Nuklear__Vec2_ *out_, const OBNC_Td *out_td)
{
	(void) out_td;
	if (ctx_(context_) != NULL && in_ != NULL && out_ != NULL) {
		copyVec2_(out_, nk_layout_space_to_screen(ctx_(context_), vec2Val_(in_)));
	}
}

void Nuklear__LayoutSpaceRectToScreen_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *in_, struct Nuklear__Rect_ *out_, const OBNC_Td *out_td)
{
	(void) out_td;
	if (ctx_(context_) != NULL && in_ != NULL && out_ != NULL) {
		copyRect_(out_, nk_layout_space_rect_to_screen(ctx_(context_), rectVal_(in_)));
	}
}

void Nuklear__LayoutSpaceRectToLocal_(Nuklear__Context_ context_, const struct Nuklear__Rect_ *in_, struct Nuklear__Rect_ *out_, const OBNC_Td *out_td)
{
	(void) out_td;
	if (ctx_(context_) != NULL && in_ != NULL && out_ != NULL) {
		copyRect_(out_, nk_layout_space_rect_to_local(ctx_(context_), rectVal_(in_)));
	}
}

/* Canvas primitives */
void Nuklear__CanvasFillArc_(Nuklear__Context_ context_, OBNC_REAL cx_, OBNC_REAL cy_, OBNC_REAL radius_, OBNC_REAL aMin_, OBNC_REAL aMax_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_fill_arc(canvas_(context_), (float) cx_, (float) cy_, (float) radius_, (float) aMin_, (float) aMax_, colorVal_(color_));
}

void Nuklear__CanvasStrokeArc_(Nuklear__Context_ context_, OBNC_REAL cx_, OBNC_REAL cy_, OBNC_REAL radius_, OBNC_REAL aMin_, OBNC_REAL aMax_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_stroke_arc(canvas_(context_), (float) cx_, (float) cy_, (float) radius_, (float) aMin_, (float) aMax_, (float) lineThickness_, colorVal_(color_));
}

void Nuklear__CanvasStrokeCurve_(Nuklear__Context_ context_, OBNC_REAL x0_, OBNC_REAL y0_, OBNC_REAL x1_, OBNC_REAL y1_, OBNC_REAL x2_, OBNC_REAL y2_, OBNC_REAL x3_, OBNC_REAL y3_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_stroke_curve(canvas_(context_), (float) x0_, (float) y0_, (float) x1_, (float) y1_, (float) x2_, (float) y2_, (float) x3_, (float) y3_, (float) lineThickness_, colorVal_(color_));
}

void Nuklear__CanvasFillPolygon_(Nuklear__Context_ context_, OBNC_REAL points_[], OBNC_INTEGER points_len, OBNC_INTEGER pointCount_, const struct Nuklear__Color_ *color_)
{
	(void) points_len;
	float points__[128]; int i_, count_;
	if (canvas_(context_) == NULL) return;
	count_ = (int) pointCount_ * 2;
	if (count_ > 128) count_ = 128;
	for (i_ = 0; i_ < count_; i_++) points__[i_] = (float) points_[i_];
	nk_fill_polygon(canvas_(context_), points__, (int) pointCount_, colorVal_(color_));
}

void Nuklear__CanvasStrokePolygon_(Nuklear__Context_ context_, OBNC_REAL points_[], OBNC_INTEGER points_len, OBNC_INTEGER pointCount_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	(void) points_len;
	float points__[128]; int i_, count_;
	if (canvas_(context_) == NULL) return;
	count_ = (int) pointCount_ * 2;
	if (count_ > 128) count_ = 128;
	for (i_ = 0; i_ < count_; i_++) points__[i_] = (float) points_[i_];
	nk_stroke_polygon(canvas_(context_), points__, (int) pointCount_, (float) lineThickness_, colorVal_(color_));
}

void Nuklear__CanvasStrokePolyline_(Nuklear__Context_ context_, OBNC_REAL points_[], OBNC_INTEGER points_len, OBNC_INTEGER pointCount_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	(void) points_len;
	float points__[128]; int i_, count_;
	if (canvas_(context_) == NULL) return;
	count_ = (int) pointCount_ * 2;
	if (count_ > 128) count_ = 128;
	for (i_ = 0; i_ < count_; i_++) points__[i_] = (float) points_[i_];
	nk_stroke_polyline(canvas_(context_), points__, (int) pointCount_, (float) lineThickness_, colorVal_(color_));
}

void Nuklear__CanvasStrokeTriangle_(Nuklear__Context_ context_, OBNC_REAL x0_, OBNC_REAL y0_, OBNC_REAL x1_, OBNC_REAL y1_, OBNC_REAL x2_, OBNC_REAL y2_, OBNC_REAL lineThickness_, const struct Nuklear__Color_ *color_)
{
	if (canvas_(context_) != NULL) nk_stroke_triangle(canvas_(context_), (float) x0_, (float) y0_, (float) x1_, (float) y1_, (float) x2_, (float) y2_, (float) lineThickness_, colorVal_(color_));
}

OBNC_REAL Nuklear__CanvasClipX_(Nuklear__Context_ context_)
{
	struct nk_command_buffer *buffer_;
	buffer_ = canvas_(context_);
	return buffer_ == NULL ? 0.0 : (OBNC_REAL) buffer_->clip.x;
}

OBNC_REAL Nuklear__CanvasClipY_(Nuklear__Context_ context_)
{
	struct nk_command_buffer *buffer_;
	buffer_ = canvas_(context_);
	return buffer_ == NULL ? 0.0 : (OBNC_REAL) buffer_->clip.y;
}

/* Style helpers */
void Nuklear__StylePushFloat_(Nuklear__Context_ context_, OBNC_INTEGER which_, OBNC_REAL value_)
{
	float *field_;
	struct nk_style *style_;
	if (ctx_(context_) == NULL) return;
	style_ = &ctx_(context_)->style;
	switch (which_) {
	case 0: field_ = &style_->button.rounding; break;
	default: return;
	}
	nk_style_push_float(ctx_(context_), field_, (float) value_);
}

void Nuklear__StylePushVec2_(Nuklear__Context_ context_, OBNC_INTEGER which_, OBNC_REAL x_, OBNC_REAL y_)
{
	struct nk_vec2 *field_;
	struct nk_style *style_;
	if (ctx_(context_) == NULL) return;
	style_ = &ctx_(context_)->style;
	switch (which_) {
	case 0: field_ = &style_->window.spacing; break;
	default: return;
	}
	nk_style_push_vec2(ctx_(context_), field_, nk_vec2((float) x_, (float) y_));
}

void Nuklear__StylePopFloat_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_style_pop_float(ctx_(context_));
}

void Nuklear__StylePopVec2_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_style_pop_vec2(ctx_(context_));
}

void Nuklear__StyleSetChartMarkers_(Nuklear__Context_ context_, int show_)
{
	if (ctx_(context_) != NULL) ctx_(context_)->style.chart.show_markers = boolVal_(show_);
}

void Nuklear__StyleSetHeaderAlign_(Nuklear__Context_ context_, OBNC_INTEGER align_)
{
	if (ctx_(context_) != NULL) ctx_(context_)->style.window.header.align = (enum nk_style_header_align) align_;
}

void Nuklear__StyleSetWindowFixedBackground_(Nuklear__Context_ context_, const struct Nuklear__Color_ *color_)
{
	if (ctx_(context_) != NULL) ctx_(context_)->style.window.fixed_background = nk_style_item_color(colorVal_(color_));
}

void Nuklear__StyleGetWindowFixedBackground_(Nuklear__Context_ context_, struct Nuklear__Color_ *color_, const OBNC_Td *color_td)
{
	(void) color_td;
	if (ctx_(context_) == NULL || color_ == NULL) return;
	{
		struct nk_color c_;
		c_ = ctx_(context_)->style.window.fixed_background.data.color;
		color_->r_ = c_.r; color_->g_ = c_.g; color_->b_ = c_.b; color_->a_ = c_.a;
	}
}

void Nuklear__StyleSetWindowSpacing_(Nuklear__Context_ context_, OBNC_REAL x_, OBNC_REAL y_)
{
	if (ctx_(context_) != NULL) ctx_(context_)->style.window.spacing = nk_vec2((float) x_, (float) y_);
}

void Nuklear__StyleSetWindowPadding_(Nuklear__Context_ context_, OBNC_REAL x_, OBNC_REAL y_)
{
	if (ctx_(context_) != NULL) ctx_(context_)->style.window.padding = nk_vec2((float) x_, (float) y_);
}

/* Extra input/layout queries needed by the demos */
OBNC_REAL Nuklear__InputMouseDeltaX_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) ctx_(context_)->input.mouse.delta.x;
}

OBNC_REAL Nuklear__InputMouseDeltaY_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) ctx_(context_)->input.mouse.delta.y;
}

OBNC_REAL Nuklear__InputMousePosX_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) ctx_(context_)->input.mouse.pos.x;
}

OBNC_REAL Nuklear__InputMousePosY_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) ctx_(context_)->input.mouse.pos.y;
}

OBNC_REAL Nuklear__InputScrollDeltaX_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) ctx_(context_)->input.mouse.scroll_delta.x;
}

OBNC_REAL Nuklear__InputScrollDeltaY_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) ctx_(context_)->input.mouse.scroll_delta.y;
}

OBNC_REAL Nuklear__DeltaTime_(Nuklear__Context_ context_)
{
	return ctx_(context_) == NULL ? 0.0 : (OBNC_REAL) ctx_(context_)->delta_time_seconds;
}

void Nuklear__WindowGetPanelBounds_(Nuklear__Context_ context_, struct Nuklear__Rect_ *bounds_, const OBNC_Td *bounds_td)
{
	struct nk_window *win_;
	(void) bounds_td;
	if (ctx_(context_) == NULL || bounds_ == NULL) return;
	win_ = ctx_(context_)->current;
	if (win_ != NULL && win_->layout != NULL) copyRect_(bounds_, win_->layout->bounds);
	else copyRect_(bounds_, nk_window_get_bounds(ctx_(context_)));
}

void Nuklear__ColorToColorF_(const struct Nuklear__Color_ *color_, struct Nuklear__ColorF_ *out_, const OBNC_Td *out_td)
{
	(void) out_td;
	if (color_ == NULL || out_ == NULL) return;
	out_->r_ = (float) color_->r_ / 255.0f;
	out_->g_ = (float) color_->g_ / 255.0f;
	out_->b_ = (float) color_->b_ / 255.0f;
	out_->a_ = (float) color_->a_ / 255.0f;
}

void Nuklear__ColorFFromColor_(const struct Nuklear__ColorF_ *in_, struct Nuklear__Color_ *out_, const OBNC_Td *out_td)
{
	(void) out_td;
	if (in_ == NULL || out_ == NULL) return;
	out_->r_ = (OBNC_INTEGER) (in_->r_ * 255.0f + 0.5f);
	out_->g_ = (OBNC_INTEGER) (in_->g_ * 255.0f + 0.5f);
	out_->b_ = (OBNC_INTEGER) (in_->b_ * 255.0f + 0.5f);
	out_->a_ = (OBNC_INTEGER) (in_->a_ * 255.0f + 0.5f);
}

void Nuklear__ColorPicker_(Nuklear__Context_ context_, const struct Nuklear__ColorF_ *in_, OBNC_INTEGER format_, struct Nuklear__ColorF_ *out_, const OBNC_Td *out_td)
{
	struct nk_colorf c_;
	(void) out_td;
	if (ctx_(context_) == NULL || in_ == NULL || out_ == NULL) return;
	c_.r = in_->r_; c_.g = in_->g_; c_.b = in_->b_; c_.a = in_->a_;
	c_ = nk_color_picker(ctx_(context_), c_, (enum nk_color_format) format_);
	out_->r_ = c_.r; out_->g_ = c_.g; out_->b_ = c_.b; out_->a_ = c_.a;
}

void Nuklear__ColorFToHSVA_(const struct Nuklear__ColorF_ *in_, OBNC_REAL *h_, OBNC_REAL *s_, OBNC_REAL *v_, OBNC_REAL *a_)
{
	float hsva[4];
	struct nk_colorf c_;
	if (in_ == NULL) return;
	c_.r = in_->r_; c_.g = in_->g_; c_.b = in_->b_; c_.a = in_->a_;
	nk_colorf_hsva_fv(hsva, c_);
	*h_ = (OBNC_REAL) hsva[0];
	*s_ = (OBNC_REAL) hsva[1];
	*v_ = (OBNC_REAL) hsva[2];
	*a_ = (OBNC_REAL) hsva[3];
}

void Nuklear__HSVAFromColorF_(OBNC_REAL h_, OBNC_REAL s_, OBNC_REAL v_, OBNC_REAL a_, struct Nuklear__ColorF_ *out_, const OBNC_Td *out_td)
{
	float hsva[4];
	struct nk_colorf c_;
	(void) out_td;
	if (out_ == NULL) return;
	hsva[0] = (float) h_; hsva[1] = (float) s_; hsva[2] = (float) v_; hsva[3] = (float) a_;
	c_ = nk_hsva_colorfv(hsva);
	out_->r_ = c_.r; out_->g_ = c_.g; out_->b_ = c_.b; out_->a_ = c_.a;
}

/* Style configurator state: snapshot/apply style sections */
void Nuklear__StyleConfigDefault_(Nuklear__Context_ context_)
{
	if (ctx_(context_) != NULL) nk_style_default(ctx_(context_));
}

void Nuklear__StyleConfigFromTable_(Nuklear__Context_ context_, struct Nuklear__Color_ table_[], OBNC_INTEGER table_len)
{
	struct nk_color colors_[NK_COLOR_COUNT];
	int i_, count_;
	if (ctx_(context_) == NULL) return;
	count_ = (int) table_len;
	if (count_ > NK_COLOR_COUNT) count_ = NK_COLOR_COUNT;
	for (i_ = 0; i_ < count_; i_++) colors_[i_] = colorVal_(&table_[i_]);
	for (; i_ < NK_COLOR_COUNT; i_++) colors_[i_] = nk_default_color_style[i_];
	nk_style_from_table(ctx_(context_), colors_);
}

void Nuklear__StyleConfigGetColor_(Nuklear__Context_ context_, OBNC_INTEGER index_, struct Nuklear__Color_ *out_, const OBNC_Td *out_td)
{
	struct ContextEntry_ *entry_;
	(void) out_td;
	if (ctx_(context_) == NULL || out_ == NULL) return;
	entry_ = ensureEntry_(ctx_(context_));
	if (entry_ == NULL || index_ < 0 || index_ >= NK_COLOR_COUNT) return;
	out_->r_ = entry_->colors[index_].r;
	out_->g_ = entry_->colors[index_].g;
	out_->b_ = entry_->colors[index_].b;
	out_->a_ = entry_->colors[index_].a;
}

void Nuklear__StyleConfigSetColor_(Nuklear__Context_ context_, OBNC_INTEGER index_, const struct Nuklear__Color_ *value_)
{
	struct ContextEntry_ *entry_;
	if (ctx_(context_) == NULL || index_ < 0 || index_ >= NK_COLOR_COUNT) return;
	entry_ = ensureEntry_(ctx_(context_));
	if (entry_ == NULL) return;
	entry_->colors[index_] = colorVal_(value_);
	nk_style_from_table(ctx_(context_), entry_->colors);
}

/* Generic style section accessors. section_ identifies the nk_style sub-struct. */
#define STYLE_SECTION_COUNT 22

void Nuklear__StyleConfigApply_(Nuklear__Context_ context_, OBNC_INTEGER section_, OBNC_INTEGER field_, OBNC_REAL floatValue_, const struct Nuklear__Color_ *colorValue_, OBNC_REAL vecX_, OBNC_REAL vecY_, int intValue_)
{
	struct nk_style *style_;
	struct nk_style_text *text_;
	struct nk_style_link *link_;
	struct nk_style_button *button_;
	struct nk_style_toggle *toggle_;
	struct nk_style_selectable *select_;
	struct nk_style_slider *slider_;
	struct nk_style_knob *knob_;
	struct nk_style_progress *progress_;
	struct nk_style_property *property_;
	struct nk_style_edit *edit_;
	struct nk_style_chart *chart_;
	struct nk_style_scrollbar *scroll_;
	struct nk_style_tab *tab_;
	struct nk_style_combo *combo_;
	struct nk_style_window *window_;
	if (ctx_(context_) == NULL) return;
	style_ = &ctx_(context_)->style;
	switch (section_) {
	case 0:
		text_ = &style_->text;
		switch (field_) {
		case 0: text_->color = colorVal_(colorValue_); break;
		case 1: text_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 2: text_->color_factor = (float) floatValue_; break;
		case 3: text_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 1:
		link_ = &style_->link;
		switch (field_) {
		case 0: link_->text_normal = colorVal_(colorValue_); break;
		case 1: link_->text_hover = colorVal_(colorValue_); break;
		case 2: link_->text_active = colorVal_(colorValue_); break;
		case 3: link_->underline = (enum nk_link_underline) intValue_; break;
		case 4: link_->underline_thickness = (float) floatValue_; break;
		case 5: link_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 6: link_->touch_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 7: link_->color_factor = (float) floatValue_; break;
		case 8: link_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 2: case 3: case 4:
		button_ = section_ == 2 ? &style_->button : (section_ == 3 ? &style_->contextual_button : &style_->menu_button);
		switch (field_) {
		case 0: button_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: button_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: button_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: button_->border_color = colorVal_(colorValue_); break;
		case 4: button_->text_background = colorVal_(colorValue_); break;
		case 5: button_->text_normal = colorVal_(colorValue_); break;
		case 6: button_->text_hover = colorVal_(colorValue_); break;
		case 7: button_->text_active = colorVal_(colorValue_); break;
		case 8: button_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 9: button_->image_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 10: button_->touch_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 11: button_->text_alignment = (nk_flags) intValue_; break;
		case 12: button_->border = (float) floatValue_; break;
		case 13: button_->rounding = (float) floatValue_; break;
		case 14: button_->color_factor_background = (float) floatValue_; break;
		case 15: button_->color_factor_text = (float) floatValue_; break;
		case 16: button_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 5: case 6:
		toggle_ = section_ == 5 ? &style_->option : &style_->checkbox;
		switch (field_) {
		case 0: toggle_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: toggle_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: toggle_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: toggle_->cursor_normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 4: toggle_->cursor_hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 5: toggle_->border_color = colorVal_(colorValue_); break;
		case 6: toggle_->text_background = colorVal_(colorValue_); break;
		case 7: toggle_->text_normal = colorVal_(colorValue_); break;
		case 8: toggle_->text_hover = colorVal_(colorValue_); break;
		case 9: toggle_->text_active = colorVal_(colorValue_); break;
		case 10: toggle_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 11: toggle_->touch_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 12: toggle_->border = (float) floatValue_; break;
		case 13: toggle_->spacing = (float) floatValue_; break;
		case 14: toggle_->color_factor = (float) floatValue_; break;
		case 15: toggle_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 7:
		select_ = &style_->selectable;
		switch (field_) {
		case 0: select_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: select_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: select_->pressed = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: select_->normal_active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 4: select_->hover_active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 5: select_->pressed_active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 6: select_->text_normal = colorVal_(colorValue_); break;
		case 7: select_->text_hover = colorVal_(colorValue_); break;
		case 8: select_->text_pressed = colorVal_(colorValue_); break;
		case 9: select_->text_normal_active = colorVal_(colorValue_); break;
		case 10: select_->text_hover_active = colorVal_(colorValue_); break;
		case 11: select_->text_pressed_active = colorVal_(colorValue_); break;
		case 12: select_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 13: select_->image_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 14: select_->touch_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 15: select_->rounding = (float) floatValue_; break;
		case 16: select_->color_factor = (float) floatValue_; break;
		case 17: select_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 8:
		slider_ = &style_->slider;
		switch (field_) {
		case 0: slider_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: slider_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: slider_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: slider_->bar_normal = colorVal_(colorValue_); break;
		case 4: slider_->bar_hover = colorVal_(colorValue_); break;
		case 5: slider_->bar_active = colorVal_(colorValue_); break;
		case 6: slider_->bar_filled = colorVal_(colorValue_); break;
		case 7: slider_->cursor_normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 8: slider_->cursor_hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 9: slider_->cursor_active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 10: slider_->cursor_size = nk_vec2((float) vecX_, (float) vecY_); break;
		case 11: slider_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 12: slider_->spacing = nk_vec2((float) vecX_, (float) vecY_); break;
		case 13: slider_->bar_height = (float) floatValue_; break;
		case 14: slider_->rounding = (float) floatValue_; break;
		case 15: slider_->color_factor = (float) floatValue_; break;
		case 16: slider_->disabled_factor = (float) floatValue_; break;
		case 17: slider_->show_buttons = intValue_; break;
		case 18: slider_->inc_symbol = (enum nk_symbol_type) intValue_; break;
		case 19: slider_->dec_symbol = (enum nk_symbol_type) intValue_; break;
		}
		break;
	case 9:
		knob_ = &style_->knob;
		switch (field_) {
		case 0: knob_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: knob_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: knob_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: knob_->border_color = colorVal_(colorValue_); break;
		case 4: knob_->knob_normal = colorVal_(colorValue_); break;
		case 5: knob_->knob_hover = colorVal_(colorValue_); break;
		case 6: knob_->knob_active = colorVal_(colorValue_); break;
		case 7: knob_->knob_border_color = colorVal_(colorValue_); break;
		case 8: knob_->cursor_normal = colorVal_(colorValue_); break;
		case 9: knob_->cursor_hover = colorVal_(colorValue_); break;
		case 10: knob_->cursor_active = colorVal_(colorValue_); break;
		case 11: knob_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 12: knob_->spacing = nk_vec2((float) vecX_, (float) vecY_); break;
		case 13: knob_->border = (float) floatValue_; break;
		case 14: knob_->knob_border = (float) floatValue_; break;
		case 15: knob_->cursor_width = (float) floatValue_; break;
		case 16: knob_->color_factor = (float) floatValue_; break;
		case 17: knob_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 10:
		progress_ = &style_->progress;
		switch (field_) {
		case 0: progress_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: progress_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: progress_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: progress_->cursor_normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 4: progress_->cursor_hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 5: progress_->cursor_active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 6: progress_->border_color = colorVal_(colorValue_); break;
		case 7: progress_->cursor_border_color = colorVal_(colorValue_); break;
		case 8: progress_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 9: progress_->rounding = (float) floatValue_; break;
		case 10: progress_->border = (float) floatValue_; break;
		case 11: progress_->cursor_border = (float) floatValue_; break;
		case 12: progress_->cursor_rounding = (float) floatValue_; break;
		case 13: progress_->color_factor = (float) floatValue_; break;
		case 14: progress_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 11:
		property_ = &style_->property;
		switch (field_) {
		case 0: property_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: property_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: property_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: property_->border_color = colorVal_(colorValue_); break;
		case 4: property_->label_normal = colorVal_(colorValue_); break;
		case 5: property_->label_hover = colorVal_(colorValue_); break;
		case 6: property_->label_active = colorVal_(colorValue_); break;
		case 7: property_->sym_left = (enum nk_symbol_type) intValue_; break;
		case 8: property_->sym_right = (enum nk_symbol_type) intValue_; break;
		case 9: property_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 10: property_->border = (float) floatValue_; break;
		case 11: property_->rounding = (float) floatValue_; break;
		case 12: property_->color_factor = (float) floatValue_; break;
		case 13: property_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 12:
		edit_ = &style_->edit;
		switch (field_) {
		case 0: edit_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: edit_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: edit_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: edit_->border_color = colorVal_(colorValue_); break;
		case 4: edit_->cursor_normal = colorVal_(colorValue_); break;
		case 5: edit_->cursor_hover = colorVal_(colorValue_); break;
		case 6: edit_->cursor_text_normal = colorVal_(colorValue_); break;
		case 7: edit_->cursor_text_hover = colorVal_(colorValue_); break;
		case 8: edit_->text_normal = colorVal_(colorValue_); break;
		case 9: edit_->text_hover = colorVal_(colorValue_); break;
		case 10: edit_->text_active = colorVal_(colorValue_); break;
		case 11: edit_->selected_normal = colorVal_(colorValue_); break;
		case 12: edit_->selected_hover = colorVal_(colorValue_); break;
		case 13: edit_->selected_text_normal = colorVal_(colorValue_); break;
		case 14: edit_->selected_text_hover = colorVal_(colorValue_); break;
		case 15: edit_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 16: edit_->border = (float) floatValue_; break;
		case 17: edit_->rounding = (float) floatValue_; break;
		case 18: edit_->cursor_size = (float) floatValue_; break;
		case 19: edit_->row_padding = (float) floatValue_; break;
		case 20: edit_->color_factor = (float) floatValue_; break;
		case 21: edit_->disabled_factor = (float) floatValue_; break;
		}
		break;
	case 13:
		chart_ = &style_->chart;
		switch (field_) {
		case 0: chart_->background = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: chart_->border_color = colorVal_(colorValue_); break;
		case 2: chart_->selected_color = colorVal_(colorValue_); break;
		case 3: chart_->color = colorVal_(colorValue_); break;
		case 4: chart_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 5: chart_->border = (float) floatValue_; break;
		case 6: chart_->rounding = (float) floatValue_; break;
		case 7: chart_->color_factor = (float) floatValue_; break;
		case 8: chart_->disabled_factor = (float) floatValue_; break;
		case 9: chart_->show_markers = boolVal_(intValue_); break;
		}
		break;
	case 14: case 15:
		scroll_ = section_ == 14 ? &style_->scrollh : &style_->scrollv;
		switch (field_) {
		case 0: scroll_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: scroll_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: scroll_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: scroll_->cursor_normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 4: scroll_->cursor_hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 5: scroll_->cursor_active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 6: scroll_->border_color = colorVal_(colorValue_); break;
		case 7: scroll_->cursor_border_color = colorVal_(colorValue_); break;
		case 8: scroll_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 9: scroll_->border = (float) floatValue_; break;
		case 10: scroll_->rounding = (float) floatValue_; break;
		case 11: scroll_->border_cursor = (float) floatValue_; break;
		case 12: scroll_->rounding_cursor = (float) floatValue_; break;
		case 13: scroll_->color_factor = (float) floatValue_; break;
		case 14: scroll_->disabled_factor = (float) floatValue_; break;
		case 15: scroll_->show_buttons = intValue_; break;
		case 16: scroll_->inc_symbol = (enum nk_symbol_type) intValue_; break;
		case 17: scroll_->dec_symbol = (enum nk_symbol_type) intValue_; break;
		}
		break;
	case 16:
		tab_ = &style_->tab;
		switch (field_) {
		case 0: tab_->background = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: tab_->border_color = colorVal_(colorValue_); break;
		case 2: tab_->text = colorVal_(colorValue_); break;
		case 3: tab_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 4: tab_->spacing = nk_vec2((float) vecX_, (float) vecY_); break;
		case 5: tab_->border = (float) floatValue_; break;
		case 6: tab_->rounding = (float) floatValue_; break;
		case 7: tab_->indent = (float) floatValue_; break;
		case 8: tab_->color_factor = (float) floatValue_; break;
		case 9: tab_->disabled_factor = (float) floatValue_; break;
		case 10: tab_->sym_minimize = (enum nk_symbol_type) intValue_; break;
		case 11: tab_->sym_maximize = (enum nk_symbol_type) intValue_; break;
		}
		break;
	case 17:
		combo_ = &style_->combo;
		switch (field_) {
		case 0: combo_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: combo_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: combo_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: combo_->border_color = colorVal_(colorValue_); break;
		case 4: combo_->label_normal = colorVal_(colorValue_); break;
		case 5: combo_->label_hover = colorVal_(colorValue_); break;
		case 6: combo_->label_active = colorVal_(colorValue_); break;
		case 7: combo_->symbol_normal = colorVal_(colorValue_); break;
		case 8: combo_->symbol_hover = colorVal_(colorValue_); break;
		case 9: combo_->symbol_active = colorVal_(colorValue_); break;
		case 10: combo_->content_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 11: combo_->button_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 12: combo_->spacing = nk_vec2((float) vecX_, (float) vecY_); break;
		case 13: combo_->border = (float) floatValue_; break;
		case 14: combo_->rounding = (float) floatValue_; break;
		case 15: combo_->color_factor = (float) floatValue_; break;
		case 16: combo_->disabled_factor = (float) floatValue_; break;
		case 17: combo_->sym_normal = (enum nk_symbol_type) intValue_; break;
		case 18: combo_->sym_hover = (enum nk_symbol_type) intValue_; break;
		case 19: combo_->sym_active = (enum nk_symbol_type) intValue_; break;
		}
		break;
	case 18:
		window_ = &style_->window;
		switch (field_) {
		case 0: window_->background = colorVal_(colorValue_); break;
		case 1: window_->fixed_background = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: window_->border_color = colorVal_(colorValue_); break;
		case 3: window_->popup_border_color = colorVal_(colorValue_); break;
		case 4: window_->combo_border_color = colorVal_(colorValue_); break;
		case 5: window_->contextual_border_color = colorVal_(colorValue_); break;
		case 6: window_->menu_border_color = colorVal_(colorValue_); break;
		case 7: window_->group_border_color = colorVal_(colorValue_); break;
		case 8: window_->tooltip_border_color = colorVal_(colorValue_); break;
		case 9: window_->scaler = nk_style_item_color(colorVal_(colorValue_)); break;
		case 10: window_->spacing = nk_vec2((float) vecX_, (float) vecY_); break;
		case 11: window_->scrollbar_size = nk_vec2((float) vecX_, (float) vecY_); break;
		case 12: window_->min_size = nk_vec2((float) vecX_, (float) vecY_); break;
		case 13: window_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 14: window_->group_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 15: window_->popup_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 16: window_->combo_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 17: window_->contextual_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 18: window_->menu_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 19: window_->tooltip_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 20: window_->tooltip_offset = nk_vec2((float) vecX_, (float) vecY_); break;
		case 21: window_->tooltip_origin = (enum nk_tooltip_pos) intValue_; break;
		case 22: window_->rounding = (float) floatValue_; break;
		case 23: window_->combo_border = (float) floatValue_; break;
		case 24: window_->contextual_border = (float) floatValue_; break;
		case 25: window_->menu_border = (float) floatValue_; break;
		case 26: window_->group_border = (float) floatValue_; break;
		case 27: window_->tooltip_border = (float) floatValue_; break;
		case 28: window_->popup_border = (float) floatValue_; break;
		case 29: window_->border = (float) floatValue_; break;
		case 30: window_->min_row_height_padding = (float) floatValue_; break;
		}
		break;
	}
}

/* Style configurator accessors for the official configurator UI */
void Nuklear__StyleConfigGetFloat_(Nuklear__Context_ context_, OBNC_INTEGER section_, OBNC_INTEGER field_, OBNC_REAL *out_)
{
	float value_; int found_;
	struct nk_style *s_;
	found_ = 1; value_ = 0.0f;
	if (ctx_(context_) == NULL) { *out_ = 0.0; return; }
	s_ = &ctx_(context_)->style;
	switch (section_) {
	case 0:
		if (field_ == 2) value_ = s_->text.color_factor;
		else if (field_ == 3) value_ = s_->text.disabled_factor;
		else found_ = 0;
		break;
	case 1:
		if (field_ == 4) value_ = s_->link.underline_thickness;
		else if (field_ == 7) value_ = s_->link.color_factor;
		else if (field_ == 8) value_ = s_->link.disabled_factor;
		else found_ = 0;
		break;
	case 2: case 3: case 4: {
		struct nk_style_button *b_ = section_ == 2 ? &s_->button : (section_ == 3 ? &s_->contextual_button : &s_->menu_button);
		switch (field_) {
		case 12: value_ = b_->border; break;
		case 13: value_ = b_->rounding; break;
		case 14: value_ = b_->color_factor_background; break;
		case 15: value_ = b_->color_factor_text; break;
		case 16: value_ = b_->disabled_factor; break;
		default: found_ = 0;
		}
		break;
	}
	case 5: case 6: {
		struct nk_style_toggle *t_ = section_ == 5 ? &s_->option : &s_->checkbox;
		switch (field_) {
		case 12: value_ = t_->border; break;
		case 13: value_ = t_->spacing; break;
		case 14: value_ = t_->color_factor; break;
		case 15: value_ = t_->disabled_factor; break;
		default: found_ = 0;
		}
		break;
	}
	case 7:
		switch (field_) {
		case 15: value_ = s_->selectable.rounding; break;
		case 16: value_ = s_->selectable.color_factor; break;
		case 17: value_ = s_->selectable.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 8:
		switch (field_) {
		case 13: value_ = s_->slider.bar_height; break;
		case 14: value_ = s_->slider.rounding; break;
		case 15: value_ = s_->slider.color_factor; break;
		case 16: value_ = s_->slider.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 9:
		switch (field_) {
		case 13: value_ = s_->knob.border; break;
		case 14: value_ = s_->knob.knob_border; break;
		case 15: value_ = s_->knob.cursor_width; break;
		case 16: value_ = s_->knob.color_factor; break;
		case 17: value_ = s_->knob.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 10:
		switch (field_) {
		case 9: value_ = s_->progress.rounding; break;
		case 10: value_ = s_->progress.border; break;
		case 11: value_ = s_->progress.cursor_border; break;
		case 12: value_ = s_->progress.cursor_rounding; break;
		case 13: value_ = s_->progress.color_factor; break;
		case 14: value_ = s_->progress.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 11:
		switch (field_) {
		case 10: value_ = s_->property.border; break;
		case 11: value_ = s_->property.rounding; break;
		case 12: value_ = s_->property.color_factor; break;
		case 13: value_ = s_->property.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 12:
		switch (field_) {
		case 16: value_ = s_->edit.border; break;
		case 17: value_ = s_->edit.rounding; break;
		case 18: value_ = s_->edit.cursor_size; break;
		case 19: value_ = s_->edit.row_padding; break;
		case 20: value_ = s_->edit.color_factor; break;
		case 21: value_ = s_->edit.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 13:
		switch (field_) {
		case 5: value_ = s_->chart.border; break;
		case 6: value_ = s_->chart.rounding; break;
		case 7: value_ = s_->chart.color_factor; break;
		case 8: value_ = s_->chart.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 14: case 15: {
		struct nk_style_scrollbar *sc_ = section_ == 14 ? &s_->scrollh : &s_->scrollv;
		switch (field_) {
		case 9: value_ = sc_->border; break;
		case 10: value_ = sc_->rounding; break;
		case 11: value_ = sc_->border_cursor; break;
		case 12: value_ = sc_->rounding_cursor; break;
		case 13: value_ = sc_->color_factor; break;
		case 14: value_ = sc_->disabled_factor; break;
		default: found_ = 0;
		}
		break;
	}
	case 16:
		switch (field_) {
		case 5: value_ = s_->tab.border; break;
		case 6: value_ = s_->tab.rounding; break;
		case 7: value_ = s_->tab.indent; break;
		case 8: value_ = s_->tab.color_factor; break;
		case 9: value_ = s_->tab.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 17:
		switch (field_) {
		case 13: value_ = s_->combo.border; break;
		case 14: value_ = s_->combo.rounding; break;
		case 15: value_ = s_->combo.color_factor; break;
		case 16: value_ = s_->combo.disabled_factor; break;
		default: found_ = 0;
		}
		break;
	case 18:
		switch (field_) {
		case 22: value_ = s_->window.rounding; break;
		case 23: value_ = s_->window.combo_border; break;
		case 24: value_ = s_->window.contextual_border; break;
		case 25: value_ = s_->window.menu_border; break;
		case 26: value_ = s_->window.group_border; break;
		case 27: value_ = s_->window.tooltip_border; break;
		case 28: value_ = s_->window.popup_border; break;
		case 29: value_ = s_->window.border; break;
		case 30: value_ = s_->window.min_row_height_padding; break;
		default: found_ = 0;
		}
		break;
	default: found_ = 0;
	}
	*out_ = found_ ? (OBNC_REAL) value_ : 0.0;
}

void Nuklear__StyleConfigGetVec2_(Nuklear__Context_ context_, OBNC_INTEGER section_, OBNC_INTEGER field_, OBNC_REAL *x_, OBNC_REAL *y_)
{
	struct nk_vec2 v_; int found_;
	struct nk_style *s_;
	found_ = 1; v_ = nk_vec2(0.0f, 0.0f);
	if (ctx_(context_) == NULL) { *x_ = 0.0; *y_ = 0.0; return; }
	s_ = &ctx_(context_)->style;
	switch (section_) {
	case 0: if (field_ == 1) v_ = s_->text.padding; else found_ = 0; break;
	case 1: if (field_ == 5) v_ = s_->link.padding; else if (field_ == 6) v_ = s_->link.touch_padding; else found_ = 0; break;
	case 2: case 3: case 4: {
		struct nk_style_button *b_ = section_ == 2 ? &s_->button : (section_ == 3 ? &s_->contextual_button : &s_->menu_button);
		if (field_ == 8) v_ = b_->padding; else if (field_ == 9) v_ = b_->image_padding; else if (field_ == 10) v_ = b_->touch_padding; else found_ = 0;
		break;
	}
	case 5: case 6: {
		struct nk_style_toggle *t_ = section_ == 5 ? &s_->option : &s_->checkbox;
		if (field_ == 10) v_ = t_->padding; else if (field_ == 11) v_ = t_->touch_padding; else found_ = 0;
		break;
	}
	case 7: if (field_ == 12) v_ = s_->selectable.padding; else if (field_ == 13) v_ = s_->selectable.image_padding; else if (field_ == 14) v_ = s_->selectable.touch_padding; else found_ = 0; break;
	case 8: if (field_ == 10) v_ = s_->slider.cursor_size; else if (field_ == 11) v_ = s_->slider.padding; else if (field_ == 12) v_ = s_->slider.spacing; else found_ = 0; break;
	case 9: if (field_ == 11) v_ = s_->knob.padding; else if (field_ == 12) v_ = s_->knob.spacing; else found_ = 0; break;
	case 10: if (field_ == 8) v_ = s_->progress.padding; else found_ = 0; break;
	case 11: if (field_ == 9) v_ = s_->property.padding; else found_ = 0; break;
	case 12: if (field_ == 15) v_ = s_->edit.padding; else found_ = 0; break;
	case 13: if (field_ == 4) v_ = s_->chart.padding; else found_ = 0; break;
	case 14: case 15: { struct nk_style_scrollbar *sc_ = section_ == 14 ? &s_->scrollh : &s_->scrollv; if (field_ == 8) v_ = sc_->padding; else found_ = 0; break; }
	case 16: if (field_ == 3) v_ = s_->tab.padding; else if (field_ == 4) v_ = s_->tab.spacing; else found_ = 0; break;
	case 17: if (field_ == 10) v_ = s_->combo.content_padding; else if (field_ == 11) v_ = s_->combo.button_padding; else if (field_ == 12) v_ = s_->combo.spacing; else found_ = 0; break;
	case 18:
		switch (field_) {
		case 10: v_ = s_->window.spacing; break;
		case 11: v_ = s_->window.scrollbar_size; break;
		case 12: v_ = s_->window.min_size; break;
		case 13: v_ = s_->window.padding; break;
		case 14: v_ = s_->window.group_padding; break;
		case 15: v_ = s_->window.popup_padding; break;
		case 16: v_ = s_->window.combo_padding; break;
		case 17: v_ = s_->window.contextual_padding; break;
		case 18: v_ = s_->window.menu_padding; break;
		case 19: v_ = s_->window.tooltip_padding; break;
		case 20: v_ = s_->window.tooltip_offset; break;
		default: found_ = 0;
		}
		break;
	default: found_ = 0;
	}
	*x_ = found_ ? (OBNC_REAL) v_.x : 0.0;
	*y_ = found_ ? (OBNC_REAL) v_.y : 0.0;
}

void Nuklear__StyleConfigGetColorField_(Nuklear__Context_ context_, OBNC_INTEGER section_, OBNC_INTEGER field_, struct Nuklear__Color_ *out_, const OBNC_Td *out_td)
{
	struct nk_color c_; int found_;
	struct nk_style *s_;
	(void) out_td;
	found_ = 1; c_ = nk_rgba(0, 0, 0, 255);
	if (ctx_(context_) == NULL || out_ == NULL) return;
	s_ = &ctx_(context_)->style;
	switch (section_) {
	case 0: if (field_ == 0) c_ = s_->text.color; else found_ = 0; break;
	case 1: if (field_ == 0) c_ = s_->link.text_normal; else if (field_ == 1) c_ = s_->link.text_hover; else if (field_ == 2) c_ = s_->link.text_active; else found_ = 0; break;
	case 2: case 3: case 4: {
		struct nk_style_button *b_ = section_ == 2 ? &s_->button : (section_ == 3 ? &s_->contextual_button : &s_->menu_button);
		switch (field_) {
		case 0: c_ = b_->normal.data.color; break;
		case 1: c_ = b_->hover.data.color; break;
		case 2: c_ = b_->active.data.color; break;
		case 3: c_ = b_->border_color; break;
		case 4: c_ = b_->text_background; break;
		case 5: c_ = b_->text_normal; break;
		case 6: c_ = b_->text_hover; break;
		case 7: c_ = b_->text_active; break;
		default: found_ = 0;
		}
		break;
	}
	case 5: case 6: {
		struct nk_style_toggle *t_ = section_ == 5 ? &s_->option : &s_->checkbox;
		switch (field_) {
		case 0: c_ = t_->normal.data.color; break;
		case 1: c_ = t_->hover.data.color; break;
		case 2: c_ = t_->active.data.color; break;
		case 3: c_ = t_->cursor_normal.data.color; break;
		case 4: c_ = t_->cursor_hover.data.color; break;
		case 5: c_ = t_->border_color; break;
		case 6: c_ = t_->text_background; break;
		case 7: c_ = t_->text_normal; break;
		case 8: c_ = t_->text_hover; break;
		case 9: c_ = t_->text_active; break;
		default: found_ = 0;
		}
		break;
	}
	case 7:
		switch (field_) {
		case 0: c_ = s_->selectable.normal.data.color; break;
		case 1: c_ = s_->selectable.hover.data.color; break;
		case 2: c_ = s_->selectable.pressed.data.color; break;
		case 3: c_ = s_->selectable.normal_active.data.color; break;
		case 4: c_ = s_->selectable.hover_active.data.color; break;
		case 5: c_ = s_->selectable.pressed_active.data.color; break;
		case 6: c_ = s_->selectable.text_normal; break;
		case 7: c_ = s_->selectable.text_hover; break;
		case 8: c_ = s_->selectable.text_pressed; break;
		case 9: c_ = s_->selectable.text_normal_active; break;
		case 10: c_ = s_->selectable.text_hover_active; break;
		case 11: c_ = s_->selectable.text_pressed_active; break;
		default: found_ = 0;
		}
		break;
	case 8:
		switch (field_) {
		case 0: c_ = s_->slider.normal.data.color; break;
		case 1: c_ = s_->slider.hover.data.color; break;
		case 2: c_ = s_->slider.active.data.color; break;
		case 3: c_ = s_->slider.bar_normal; break;
		case 4: c_ = s_->slider.bar_hover; break;
		case 5: c_ = s_->slider.bar_active; break;
		case 6: c_ = s_->slider.bar_filled; break;
		case 7: c_ = s_->slider.cursor_normal.data.color; break;
		case 8: c_ = s_->slider.cursor_hover.data.color; break;
		case 9: c_ = s_->slider.cursor_active.data.color; break;
		default: found_ = 0;
		}
		break;
	case 9:
		switch (field_) {
		case 0: c_ = s_->knob.normal.data.color; break;
		case 1: c_ = s_->knob.hover.data.color; break;
		case 2: c_ = s_->knob.active.data.color; break;
		case 3: c_ = s_->knob.border_color; break;
		case 4: c_ = s_->knob.knob_normal; break;
		case 5: c_ = s_->knob.knob_hover; break;
		case 6: c_ = s_->knob.knob_active; break;
		case 7: c_ = s_->knob.knob_border_color; break;
		case 8: c_ = s_->knob.cursor_normal; break;
		case 9: c_ = s_->knob.cursor_hover; break;
		case 10: c_ = s_->knob.cursor_active; break;
		default: found_ = 0;
		}
		break;
	case 10:
		switch (field_) {
		case 0: c_ = s_->progress.normal.data.color; break;
		case 1: c_ = s_->progress.hover.data.color; break;
		case 2: c_ = s_->progress.active.data.color; break;
		case 3: c_ = s_->progress.cursor_normal.data.color; break;
		case 4: c_ = s_->progress.cursor_hover.data.color; break;
		case 5: c_ = s_->progress.cursor_active.data.color; break;
		case 6: c_ = s_->progress.border_color; break;
		case 7: c_ = s_->progress.cursor_border_color; break;
		default: found_ = 0;
		}
		break;
	case 11:
		switch (field_) {
		case 0: c_ = s_->property.normal.data.color; break;
		case 1: c_ = s_->property.hover.data.color; break;
		case 2: c_ = s_->property.active.data.color; break;
		case 3: c_ = s_->property.border_color; break;
		case 4: c_ = s_->property.label_normal; break;
		case 5: c_ = s_->property.label_hover; break;
		case 6: c_ = s_->property.label_active; break;
		default: found_ = 0;
		}
		break;
	case 12:
		switch (field_) {
		case 0: c_ = s_->edit.normal.data.color; break;
		case 1: c_ = s_->edit.hover.data.color; break;
		case 2: c_ = s_->edit.active.data.color; break;
		case 3: c_ = s_->edit.border_color; break;
		case 4: c_ = s_->edit.cursor_normal; break;
		case 5: c_ = s_->edit.cursor_hover; break;
		case 6: c_ = s_->edit.cursor_text_normal; break;
		case 7: c_ = s_->edit.cursor_text_hover; break;
		case 8: c_ = s_->edit.text_normal; break;
		case 9: c_ = s_->edit.text_hover; break;
		case 10: c_ = s_->edit.text_active; break;
		case 11: c_ = s_->edit.selected_normal; break;
		case 12: c_ = s_->edit.selected_hover; break;
		case 13: c_ = s_->edit.selected_text_normal; break;
		case 14: c_ = s_->edit.selected_text_hover; break;
		default: found_ = 0;
		}
		break;
	case 13:
		switch (field_) {
		case 0: c_ = s_->chart.background.data.color; break;
		case 1: c_ = s_->chart.border_color; break;
		case 2: c_ = s_->chart.selected_color; break;
		case 3: c_ = s_->chart.color; break;
		default: found_ = 0;
		}
		break;
	case 14: case 15: {
		struct nk_style_scrollbar *sc_ = section_ == 14 ? &s_->scrollh : &s_->scrollv;
		switch (field_) {
		case 0: c_ = sc_->normal.data.color; break;
		case 1: c_ = sc_->hover.data.color; break;
		case 2: c_ = sc_->active.data.color; break;
		case 3: c_ = sc_->cursor_normal.data.color; break;
		case 4: c_ = sc_->cursor_hover.data.color; break;
		case 5: c_ = sc_->cursor_active.data.color; break;
		case 6: c_ = sc_->border_color; break;
		case 7: c_ = sc_->cursor_border_color; break;
		default: found_ = 0;
		}
		break;
	}
	case 16:
		switch (field_) {
		case 0: c_ = s_->tab.background.data.color; break;
		case 1: c_ = s_->tab.border_color; break;
		case 2: c_ = s_->tab.text; break;
		default: found_ = 0;
		}
		break;
	case 17:
		switch (field_) {
		case 0: c_ = s_->combo.normal.data.color; break;
		case 1: c_ = s_->combo.hover.data.color; break;
		case 2: c_ = s_->combo.active.data.color; break;
		case 3: c_ = s_->combo.border_color; break;
		case 4: c_ = s_->combo.label_normal; break;
		case 5: c_ = s_->combo.label_hover; break;
		case 6: c_ = s_->combo.label_active; break;
		case 7: c_ = s_->combo.symbol_normal; break;
		case 8: c_ = s_->combo.symbol_hover; break;
		case 9: c_ = s_->combo.symbol_active; break;
		default: found_ = 0;
		}
		break;
	case 18:
		switch (field_) {
		case 0: c_ = s_->window.background; break;
		case 1: c_ = s_->window.fixed_background.data.color; break;
		case 2: c_ = s_->window.border_color; break;
		case 3: c_ = s_->window.popup_border_color; break;
		case 4: c_ = s_->window.combo_border_color; break;
		case 5: c_ = s_->window.contextual_border_color; break;
		case 6: c_ = s_->window.menu_border_color; break;
		case 7: c_ = s_->window.group_border_color; break;
		case 8: c_ = s_->window.tooltip_border_color; break;
		case 9: c_ = s_->window.scaler.data.color; break;
		default: found_ = 0;
		}
		break;
	default: found_ = 0;
	}
	if (found_) {
		out_->r_ = c_.r; out_->g_ = c_.g; out_->b_ = c_.b; out_->a_ = c_.a;
	}
}

void Nuklear__StyleConfigGetInt_(Nuklear__Context_ context_, OBNC_INTEGER section_, OBNC_INTEGER field_, OBNC_INTEGER *out_)
{
	int value_; int found_;
	struct nk_style *s_;
	found_ = 1; value_ = 0;
	if (ctx_(context_) == NULL) { *out_ = 0; return; }
	s_ = &ctx_(context_)->style;
	switch (section_) {
	case 1: if (field_ == 3) value_ = (int) s_->link.underline; else found_ = 0; break;
	case 2: case 3: case 4: {
		struct nk_style_button *b_ = section_ == 2 ? &s_->button : (section_ == 3 ? &s_->contextual_button : &s_->menu_button);
		if (field_ == 11) value_ = (int) b_->text_alignment; else found_ = 0;
		break;
	}
	case 8: if (field_ == 17) value_ = s_->slider.show_buttons; else if (field_ == 18) value_ = (int) s_->slider.inc_symbol; else if (field_ == 19) value_ = (int) s_->slider.dec_symbol; else found_ = 0; break;
	case 11: if (field_ == 7) value_ = (int) s_->property.sym_left; else if (field_ == 8) value_ = (int) s_->property.sym_right; else found_ = 0; break;
	case 13: if (field_ == 9) value_ = s_->chart.show_markers ? 1 : 0; else found_ = 0; break;
	case 14: case 15: { struct nk_style_scrollbar *sc_ = section_ == 14 ? &s_->scrollh : &s_->scrollv; if (field_ == 15) value_ = sc_->show_buttons; else if (field_ == 16) value_ = (int) sc_->inc_symbol; else if (field_ == 17) value_ = (int) sc_->dec_symbol; else found_ = 0; break; }
	case 16: if (field_ == 10) value_ = (int) s_->tab.sym_minimize; else if (field_ == 11) value_ = (int) s_->tab.sym_maximize; else found_ = 0; break;
	case 17: if (field_ == 17) value_ = (int) s_->combo.sym_normal; else if (field_ == 18) value_ = (int) s_->combo.sym_hover; else if (field_ == 19) value_ = (int) s_->combo.sym_active; else found_ = 0; break;
	case 18: if (field_ == 21) value_ = (int) s_->window.tooltip_origin; else found_ = 0; break;
	default: found_ = 0;
	}
	*out_ = found_ ? (OBNC_INTEGER) value_ : 0;
}

static struct nk_style_button *styleButtonFor_(struct nk_style *s_, int section_)
{
	switch (section_) {
	case 2: return &s_->button;
	case 3: return &s_->contextual_button;
	case 4: return &s_->menu_button;
	case 19: return &s_->slider.inc_button;
	case 20: return &s_->slider.dec_button;
	case 21: return &s_->scrollh.inc_button;
	case 22: return &s_->scrollh.dec_button;
	case 23: return &s_->scrollv.inc_button;
	case 24: return &s_->scrollv.dec_button;
	case 25: return &s_->property.inc_button;
	case 26: return &s_->property.dec_button;
	case 27: return &s_->tab.tab_maximize_button;
	case 28: return &s_->tab.tab_minimize_button;
	case 29: return &s_->tab.node_maximize_button;
	case 30: return &s_->tab.node_minimize_button;
	case 31: return &s_->combo.button;
	case 32: return &s_->window.header.close_button;
	case 33: return &s_->window.header.minimize_button;
	case 40: return &s_->slider.inc_button;
	case 41: return &s_->slider.dec_button;
	case 42: return &s_->scrollh.inc_button;
	case 43: return &s_->scrollh.dec_button;
	case 44: return &s_->property.inc_button;
	case 45: return &s_->property.dec_button;
	default: return NULL;
	}
}

static struct nk_style_edit *styleEditFor_(struct nk_style *s_, int section_)
{
	if (section_ == 12) return &s_->edit;
	if (section_ == 46) return &s_->property.edit;
	return NULL;
}

static struct nk_style_scrollbar *styleScrollFor_(struct nk_style *s_, int section_)
{
	if (section_ == 14) return &s_->scrollh;
	if (section_ == 15) return &s_->scrollv;
	if (section_ == 47) return &s_->edit.scrollbar;
	return NULL;
}

static struct nk_style_window_header *styleHeaderFor_(struct nk_style *s_, int section_)
{
	return section_ == 36 ? &s_->window.header : NULL;
}

void Nuklear__StyleConfigApplyNested_(Nuklear__Context_ context_, OBNC_INTEGER section_, OBNC_INTEGER field_, OBNC_REAL floatValue_, const struct Nuklear__Color_ *colorValue_, OBNC_REAL vecX_, OBNC_REAL vecY_, OBNC_INTEGER intValue_)
{
	struct nk_style *s_;
	struct nk_style_button *b_;
	struct nk_style_edit *e_;
	struct nk_style_scrollbar *sc_;
	struct nk_style_window_header *h_;
	if (ctx_(context_) == NULL) return;
	s_ = &ctx_(context_)->style;
	b_ = styleButtonFor_(s_, (int) section_);
	if (b_ != NULL && section_ >= 19 && section_ != 36) {
		switch (field_) {
		case 0: b_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: b_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: b_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: b_->border_color = colorVal_(colorValue_); break;
		case 4: b_->text_background = colorVal_(colorValue_); break;
		case 5: b_->text_normal = colorVal_(colorValue_); break;
		case 6: b_->text_hover = colorVal_(colorValue_); break;
		case 7: b_->text_active = colorVal_(colorValue_); break;
		case 8: b_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 9: b_->image_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 10: b_->touch_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 11: b_->text_alignment = (nk_flags) intValue_; break;
		case 12: b_->border = (float) floatValue_; break;
		case 13: b_->rounding = (float) floatValue_; break;
		case 14: b_->color_factor_background = (float) floatValue_; break;
		case 15: b_->color_factor_text = (float) floatValue_; break;
		case 16: b_->disabled_factor = (float) floatValue_; break;
		}
		return;
	}
	e_ = styleEditFor_(s_, (int) section_);
	if (e_ != NULL && section_ == 46) {
		switch (field_) {
		case 0: e_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: e_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: e_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: e_->border_color = colorVal_(colorValue_); break;
		case 4: e_->cursor_normal = colorVal_(colorValue_); break;
		case 5: e_->cursor_hover = colorVal_(colorValue_); break;
		case 6: e_->cursor_text_normal = colorVal_(colorValue_); break;
		case 7: e_->cursor_text_hover = colorVal_(colorValue_); break;
		case 8: e_->text_normal = colorVal_(colorValue_); break;
		case 9: e_->text_hover = colorVal_(colorValue_); break;
		case 10: e_->text_active = colorVal_(colorValue_); break;
		case 11: e_->selected_normal = colorVal_(colorValue_); break;
		case 12: e_->selected_hover = colorVal_(colorValue_); break;
		case 13: e_->selected_text_normal = colorVal_(colorValue_); break;
		case 14: e_->selected_text_hover = colorVal_(colorValue_); break;
		case 15: e_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 16: e_->border = (float) floatValue_; break;
		case 17: e_->rounding = (float) floatValue_; break;
		case 18: e_->cursor_size = (float) floatValue_; break;
		case 19: e_->row_padding = (float) floatValue_; break;
		case 20: e_->color_factor = (float) floatValue_; break;
		case 21: e_->disabled_factor = (float) floatValue_; break;
		}
		return;
	}
	sc_ = styleScrollFor_(s_, (int) section_);
	if (sc_ != NULL && section_ == 47) {
		switch (field_) {
		case 0: sc_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: sc_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: sc_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: sc_->cursor_normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 4: sc_->cursor_hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 5: sc_->cursor_active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 6: sc_->border_color = colorVal_(colorValue_); break;
		case 7: sc_->cursor_border_color = colorVal_(colorValue_); break;
		case 8: sc_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 9: sc_->border = (float) floatValue_; break;
		case 10: sc_->rounding = (float) floatValue_; break;
		case 11: sc_->border_cursor = (float) floatValue_; break;
		case 12: sc_->rounding_cursor = (float) floatValue_; break;
		case 13: sc_->color_factor = (float) floatValue_; break;
		case 14: sc_->disabled_factor = (float) floatValue_; break;
		}
		return;
	}
	h_ = styleHeaderFor_(s_, (int) section_);
	if (h_ != NULL) {
		switch (field_) {
		case 0: h_->normal = nk_style_item_color(colorVal_(colorValue_)); break;
		case 1: h_->hover = nk_style_item_color(colorVal_(colorValue_)); break;
		case 2: h_->active = nk_style_item_color(colorVal_(colorValue_)); break;
		case 3: h_->label_normal = colorVal_(colorValue_); break;
		case 4: h_->label_hover = colorVal_(colorValue_); break;
		case 5: h_->label_active = colorVal_(colorValue_); break;
		case 6: h_->padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 7: h_->label_padding = nk_vec2((float) vecX_, (float) vecY_); break;
		case 8: h_->spacing = nk_vec2((float) vecX_, (float) vecY_); break;
		case 9: h_->align = (enum nk_style_header_align) intValue_; break;
		case 10: h_->close_symbol = (enum nk_symbol_type) intValue_; break;
		case 11: h_->minimize_symbol = (enum nk_symbol_type) intValue_; break;
		case 12: h_->maximize_symbol = (enum nk_symbol_type) intValue_; break;
		}
	}
}

void Nuklear__StyleConfigGetNested_(Nuklear__Context_ context_, OBNC_INTEGER section_, OBNC_INTEGER field_, OBNC_REAL *floatOut_, struct Nuklear__Color_ *colorOut_, const OBNC_Td *color_td, OBNC_REAL *vecX_, OBNC_REAL *vecY_, OBNC_INTEGER *intOut_)
{
	struct nk_style *s_;
	struct nk_style_button *b_;
	struct nk_style_edit *e_;
	struct nk_style_scrollbar *sc_;
	struct nk_style_window_header *h_;
	(void) color_td;
	*floatOut_ = 0.0; *vecX_ = 0.0; *vecY_ = 0.0; *intOut_ = 0;
	colorOut_->r_ = 0; colorOut_->g_ = 0; colorOut_->b_ = 0; colorOut_->a_ = 255;
	if (ctx_(context_) == NULL) return;
	s_ = &ctx_(context_)->style;
	b_ = styleButtonFor_(s_, (int) section_);
	if (b_ != NULL && section_ >= 19 && section_ != 36) {
		switch (field_) {
		case 0: colorOut_->r_ = b_->normal.data.color.r; colorOut_->g_ = b_->normal.data.color.g; colorOut_->b_ = b_->normal.data.color.b; colorOut_->a_ = b_->normal.data.color.a; break;
		case 1: colorOut_->r_ = b_->hover.data.color.r; colorOut_->g_ = b_->hover.data.color.g; colorOut_->b_ = b_->hover.data.color.b; colorOut_->a_ = b_->hover.data.color.a; break;
		case 2: colorOut_->r_ = b_->active.data.color.r; colorOut_->g_ = b_->active.data.color.g; colorOut_->b_ = b_->active.data.color.b; colorOut_->a_ = b_->active.data.color.a; break;
		case 3: colorOut_->r_ = b_->border_color.r; colorOut_->g_ = b_->border_color.g; colorOut_->b_ = b_->border_color.b; colorOut_->a_ = b_->border_color.a; break;
		case 4: colorOut_->r_ = b_->text_background.r; colorOut_->g_ = b_->text_background.g; colorOut_->b_ = b_->text_background.b; colorOut_->a_ = b_->text_background.a; break;
		case 5: colorOut_->r_ = b_->text_normal.r; colorOut_->g_ = b_->text_normal.g; colorOut_->b_ = b_->text_normal.b; colorOut_->a_ = b_->text_normal.a; break;
		case 6: colorOut_->r_ = b_->text_hover.r; colorOut_->g_ = b_->text_hover.g; colorOut_->b_ = b_->text_hover.b; colorOut_->a_ = b_->text_hover.a; break;
		case 7: colorOut_->r_ = b_->text_active.r; colorOut_->g_ = b_->text_active.g; colorOut_->b_ = b_->text_active.b; colorOut_->a_ = b_->text_active.a; break;
		case 8: *vecX_ = b_->padding.x; *vecY_ = b_->padding.y; break;
		case 9: *vecX_ = b_->image_padding.x; *vecY_ = b_->image_padding.y; break;
		case 10: *vecX_ = b_->touch_padding.x; *vecY_ = b_->touch_padding.y; break;
		case 11: *intOut_ = (OBNC_INTEGER) b_->text_alignment; break;
		case 12: *floatOut_ = b_->border; break;
		case 13: *floatOut_ = b_->rounding; break;
		case 14: *floatOut_ = b_->color_factor_background; break;
		case 15: *floatOut_ = b_->color_factor_text; break;
		case 16: *floatOut_ = b_->disabled_factor; break;
		}
		return;
	}
	e_ = styleEditFor_(s_, (int) section_);
	if (e_ != NULL && section_ == 46) {
		switch (field_) {
		case 0: colorOut_->r_ = e_->normal.data.color.r; colorOut_->g_ = e_->normal.data.color.g; colorOut_->b_ = e_->normal.data.color.b; colorOut_->a_ = e_->normal.data.color.a; break;
		case 1: colorOut_->r_ = e_->hover.data.color.r; colorOut_->g_ = e_->hover.data.color.g; colorOut_->b_ = e_->hover.data.color.b; colorOut_->a_ = e_->hover.data.color.a; break;
		case 2: colorOut_->r_ = e_->active.data.color.r; colorOut_->g_ = e_->active.data.color.g; colorOut_->b_ = e_->active.data.color.b; colorOut_->a_ = e_->active.data.color.a; break;
		case 3: colorOut_->r_ = e_->border_color.r; colorOut_->g_ = e_->border_color.g; colorOut_->b_ = e_->border_color.b; colorOut_->a_ = e_->border_color.a; break;
		case 4: colorOut_->r_ = e_->cursor_normal.r; colorOut_->g_ = e_->cursor_normal.g; colorOut_->b_ = e_->cursor_normal.b; colorOut_->a_ = e_->cursor_normal.a; break;
		case 5: colorOut_->r_ = e_->cursor_hover.r; colorOut_->g_ = e_->cursor_hover.g; colorOut_->b_ = e_->cursor_hover.b; colorOut_->a_ = e_->cursor_hover.a; break;
		case 6: colorOut_->r_ = e_->cursor_text_normal.r; colorOut_->g_ = e_->cursor_text_normal.g; colorOut_->b_ = e_->cursor_text_normal.b; colorOut_->a_ = e_->cursor_text_normal.a; break;
		case 7: colorOut_->r_ = e_->cursor_text_hover.r; colorOut_->g_ = e_->cursor_text_hover.g; colorOut_->b_ = e_->cursor_text_hover.b; colorOut_->a_ = e_->cursor_text_hover.a; break;
		case 8: colorOut_->r_ = e_->text_normal.r; colorOut_->g_ = e_->text_normal.g; colorOut_->b_ = e_->text_normal.b; colorOut_->a_ = e_->text_normal.a; break;
		case 9: colorOut_->r_ = e_->text_hover.r; colorOut_->g_ = e_->text_hover.g; colorOut_->b_ = e_->text_hover.b; colorOut_->a_ = e_->text_hover.a; break;
		case 10: colorOut_->r_ = e_->text_active.r; colorOut_->g_ = e_->text_active.g; colorOut_->b_ = e_->text_active.b; colorOut_->a_ = e_->text_active.a; break;
		case 11: colorOut_->r_ = e_->selected_normal.r; colorOut_->g_ = e_->selected_normal.g; colorOut_->b_ = e_->selected_normal.b; colorOut_->a_ = e_->selected_normal.a; break;
		case 12: colorOut_->r_ = e_->selected_hover.r; colorOut_->g_ = e_->selected_hover.g; colorOut_->b_ = e_->selected_hover.b; colorOut_->a_ = e_->selected_hover.a; break;
		case 13: colorOut_->r_ = e_->selected_text_normal.r; colorOut_->g_ = e_->selected_text_normal.g; colorOut_->b_ = e_->selected_text_normal.b; colorOut_->a_ = e_->selected_text_normal.a; break;
		case 14: colorOut_->r_ = e_->selected_text_hover.r; colorOut_->g_ = e_->selected_text_hover.g; colorOut_->b_ = e_->selected_text_hover.b; colorOut_->a_ = e_->selected_text_hover.a; break;
		case 15: *vecX_ = e_->padding.x; *vecY_ = e_->padding.y; break;
		case 16: *floatOut_ = e_->border; break;
		case 17: *floatOut_ = e_->rounding; break;
		case 18: *floatOut_ = e_->cursor_size; break;
		case 19: *floatOut_ = e_->row_padding; break;
		case 20: *floatOut_ = e_->color_factor; break;
		case 21: *floatOut_ = e_->disabled_factor; break;
		}
		return;
	}
	sc_ = styleScrollFor_(s_, (int) section_);
	if (sc_ != NULL && section_ == 47) {
		switch (field_) {
		case 0: colorOut_->r_ = sc_->normal.data.color.r; colorOut_->g_ = sc_->normal.data.color.g; colorOut_->b_ = sc_->normal.data.color.b; colorOut_->a_ = sc_->normal.data.color.a; break;
		case 1: colorOut_->r_ = sc_->hover.data.color.r; colorOut_->g_ = sc_->hover.data.color.g; colorOut_->b_ = sc_->hover.data.color.b; colorOut_->a_ = sc_->hover.data.color.a; break;
		case 2: colorOut_->r_ = sc_->active.data.color.r; colorOut_->g_ = sc_->active.data.color.g; colorOut_->b_ = sc_->active.data.color.b; colorOut_->a_ = sc_->active.data.color.a; break;
		case 3: colorOut_->r_ = sc_->cursor_normal.data.color.r; colorOut_->g_ = sc_->cursor_normal.data.color.g; colorOut_->b_ = sc_->cursor_normal.data.color.b; colorOut_->a_ = sc_->cursor_normal.data.color.a; break;
		case 4: colorOut_->r_ = sc_->cursor_hover.data.color.r; colorOut_->g_ = sc_->cursor_hover.data.color.g; colorOut_->b_ = sc_->cursor_hover.data.color.b; colorOut_->a_ = sc_->cursor_hover.data.color.a; break;
		case 5: colorOut_->r_ = sc_->cursor_active.data.color.r; colorOut_->g_ = sc_->cursor_active.data.color.g; colorOut_->b_ = sc_->cursor_active.data.color.b; colorOut_->a_ = sc_->cursor_active.data.color.a; break;
		case 6: colorOut_->r_ = sc_->border_color.r; colorOut_->g_ = sc_->border_color.g; colorOut_->b_ = sc_->border_color.b; colorOut_->a_ = sc_->border_color.a; break;
		case 7: colorOut_->r_ = sc_->cursor_border_color.r; colorOut_->g_ = sc_->cursor_border_color.g; colorOut_->b_ = sc_->cursor_border_color.b; colorOut_->a_ = sc_->cursor_border_color.a; break;
		case 8: *vecX_ = sc_->padding.x; *vecY_ = sc_->padding.y; break;
		case 9: *floatOut_ = sc_->border; break;
		case 10: *floatOut_ = sc_->rounding; break;
		case 11: *floatOut_ = sc_->border_cursor; break;
		case 12: *floatOut_ = sc_->rounding_cursor; break;
		case 13: *floatOut_ = sc_->color_factor; break;
		case 14: *floatOut_ = sc_->disabled_factor; break;
		}
		return;
	}
	h_ = styleHeaderFor_(s_, (int) section_);
	if (h_ != NULL) {
		switch (field_) {
		case 0: colorOut_->r_ = h_->normal.data.color.r; colorOut_->g_ = h_->normal.data.color.g; colorOut_->b_ = h_->normal.data.color.b; colorOut_->a_ = h_->normal.data.color.a; break;
		case 1: colorOut_->r_ = h_->hover.data.color.r; colorOut_->g_ = h_->hover.data.color.g; colorOut_->b_ = h_->hover.data.color.b; colorOut_->a_ = h_->hover.data.color.a; break;
		case 2: colorOut_->r_ = h_->active.data.color.r; colorOut_->g_ = h_->active.data.color.g; colorOut_->b_ = h_->active.data.color.b; colorOut_->a_ = h_->active.data.color.a; break;
		case 3: colorOut_->r_ = h_->label_normal.r; colorOut_->g_ = h_->label_normal.g; colorOut_->b_ = h_->label_normal.b; colorOut_->a_ = h_->label_normal.a; break;
		case 4: colorOut_->r_ = h_->label_hover.r; colorOut_->g_ = h_->label_hover.g; colorOut_->b_ = h_->label_hover.b; colorOut_->a_ = h_->label_hover.a; break;
		case 5: colorOut_->r_ = h_->label_active.r; colorOut_->g_ = h_->label_active.g; colorOut_->b_ = h_->label_active.b; colorOut_->a_ = h_->label_active.a; break;
		case 6: *vecX_ = h_->padding.x; *vecY_ = h_->padding.y; break;
		case 7: *vecX_ = h_->label_padding.x; *vecY_ = h_->label_padding.y; break;
		case 8: *vecX_ = h_->spacing.x; *vecY_ = h_->spacing.y; break;
		case 9: *intOut_ = (OBNC_INTEGER) h_->align; break;
		case 10: *intOut_ = (OBNC_INTEGER) h_->close_symbol; break;
		case 11: *intOut_ = (OBNC_INTEGER) h_->minimize_symbol; break;
		case 12: *intOut_ = (OBNC_INTEGER) h_->maximize_symbol; break;
		}
	}
}


/* Edit helpers for the official Input section */
static nk_plugin_filter editFilter_(OBNC_INTEGER filter_)
{
	switch (filter_) {
	case Nuklear__FilterAscii_: return nk_filter_ascii;
	case Nuklear__FilterFloat_: return nk_filter_float;
	case Nuklear__FilterDecimal_: return nk_filter_decimal;
	case Nuklear__FilterHex_: return nk_filter_hex;
	case Nuklear__FilterOct_: return nk_filter_oct;
	case Nuklear__FilterBinary_: return nk_filter_binary;
	default: return nk_filter_default;
	}
}

unsigned OBNC_INTEGER Nuklear__EditStringFiltered_(Nuklear__Context_ context_, unsigned OBNC_INTEGER flags_, char buffer_[], OBNC_INTEGER buffer_len, OBNC_INTEGER filter_)
{
	int length_;
	unsigned OBNC_INTEGER result_;
	if (ctx_(context_) == NULL || buffer_len <= 0) return 0;
	length_ = 0;
	while (length_ < (int) buffer_len && buffer_[length_] != '\0') length_++;
	result_ = (unsigned OBNC_INTEGER) nk_edit_string(
		ctx_(context_), (nk_flags) flags_, buffer_, &length_, (int) buffer_len,
		editFilter_(filter_));
	if (length_ >= (int) buffer_len) length_ = (int) buffer_len - 1;
	buffer_[length_] = '\0';
	return result_;
}

unsigned OBNC_INTEGER Nuklear__EditStringZeroTerminated_(Nuklear__Context_ context_, unsigned OBNC_INTEGER flags_, char buffer_[], OBNC_INTEGER buffer_len, OBNC_INTEGER filter_)
{
	if (ctx_(context_) == NULL || buffer_len <= 0) return 0;
	return (unsigned OBNC_INTEGER) nk_edit_string_zero_terminated(
		ctx_(context_), (nk_flags) flags_, buffer_, (int) buffer_len,
		editFilter_(filter_));
}


int Nuklear__ButtonSymbol_(Nuklear__Context_ context_, OBNC_INTEGER symbol_)
{
	return ctx_(context_) != NULL && nk_button_symbol(ctx_(context_), (enum nk_symbol_type) symbol_) ? 1 : 0;
}
