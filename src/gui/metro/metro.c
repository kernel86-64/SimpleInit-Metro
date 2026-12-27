// SPDX-License-Identifier: LGPL-3.0-or-later
#include "metro.h"
#include <string.h>
#include "gui/font.h"
#include "gui/tools.h"
#ifdef EXYNOS_SIMPLE_INIT
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include "ExynosCharger.h"
#endif

const lv_font_t *metro_heading, *metro_glyph;

static const lv_font_t *face(char *file,int size,const lv_font_t *fallback){
	lv_font_t *font=lv_ft_init_rootfs(file,size,0);
	if(!font)return fallback;
	font->fallback=fallback;
	return font;
}

void metro_fonts(void){
	// Preserve the original CJK and symbol fallbacks for untranslated apps.
	gui_font=face("/etc/metro.ttf",gui_font_size,gui_font);
	gui_font_small=face("/etc/metro.ttf",gui_font_size_small,gui_font_small);
	metro_heading=face("/etc/metro.ttf",gui_h>=1000?60:43,gui_font);
	metro_glyph=face("/etc/symbols.ttf",gui_h>=1000?64:44,gui_font);
}

static void apply(lv_theme_t *theme,lv_obj_t *obj){
	(void)theme;
	if(!lv_obj_get_parent(obj)){
		lv_obj_set_style_bg_color(obj,lv_color_black(),0);
		lv_obj_set_style_text_color(obj,lv_color_white(),0);
	}
	if(lv_obj_check_type(obj,&lv_obj_class)||lv_obj_check_type(obj,&lv_btn_class)||
	   lv_obj_check_type(obj,&lv_textarea_class)||lv_obj_check_type(obj,&lv_dropdown_class)||
	   lv_obj_check_type(obj,&lv_btnmatrix_class)||lv_obj_check_type(obj,&lv_msgbox_class)){
		lv_obj_set_style_radius(obj,0,0);
		lv_obj_set_style_shadow_width(obj,0,0);
		lv_obj_set_style_outline_color(obj,lv_color_hex(METRO_CYAN),LV_STATE_FOCUS_KEY);
	}
	if(lv_obj_check_type(obj,&lv_btn_class)){
		lv_obj_set_style_bg_color(obj,lv_color_hex(0x333333),0);
		lv_obj_set_style_bg_color(obj,lv_color_hex(METRO_BLUE),LV_STATE_CHECKED);
		lv_obj_set_style_bg_color(obj,lv_color_hex(0x005A9E),LV_STATE_PRESSED);
		lv_obj_set_style_text_color(obj,lv_color_white(),0);
	}
	if(lv_obj_check_type(obj,&lv_btnmatrix_class)){
		lv_obj_set_style_radius(obj,0,LV_PART_ITEMS);
		lv_obj_set_style_bg_color(obj,lv_color_hex(0x303030),LV_PART_ITEMS);
		lv_obj_set_style_bg_color(obj,lv_color_hex(METRO_BLUE),LV_PART_ITEMS|LV_STATE_PRESSED);
	}
	if(lv_obj_check_type(obj,&lv_textarea_class)){
		lv_obj_set_style_border_color(obj,lv_color_hex(0x888888),0);
		lv_obj_set_style_border_color(obj,lv_color_hex(METRO_BLUE),LV_STATE_FOCUSED);
	}
}

lv_theme_t *metro_theme(lv_theme_t *base){
	static lv_theme_t theme;
	theme=*base;
	lv_theme_set_parent(&theme,base);
	lv_theme_set_apply_cb(&theme,apply);
	return &theme;
}

#ifdef EXYNOS_SIMPLE_INIT
static void battery_refresh(lv_timer_t *timer){
	lv_obj_t *label=timer->user_data;
	EXYNOS_CHARGER_PROTOCOL *charger;
	EXYNOS_CHARGER_STATE state;
	static EFI_GUID guid=EXYNOS_CHARGER_PROTOCOL_GUID;
	if(EFI_ERROR(gBS->LocateProtocol(&guid,NULL,(VOID**)&charger))||
	   EFI_ERROR(charger->GetState(charger,&state))||!state.Millivolts){
		lv_obj_set_hidden(label,true);
		return;
	}
	unsigned pct=state.Percent;
	const char *icon=pct<10?LV_SYMBOL_BATTERY_EMPTY:pct<30?LV_SYMBOL_BATTERY_1:
		pct<60?LV_SYMBOL_BATTERY_2:pct<85?LV_SYMBOL_BATTERY_3:LV_SYMBOL_BATTERY_FULL;
	lv_label_set_text_fmt(label,"%u%%  %s%s",pct,icon,state.Charging?"  \uf0e7":"");
	lv_obj_set_hidden(label,false);
}

static void battery_delete(lv_event_t *event){
	lv_timer_del(lv_event_get_user_data(event));
}
#endif

void metro_battery(lv_obj_t *parent){
#ifdef EXYNOS_SIMPLE_INIT
	lv_obj_t *label=lv_label_create(parent);
	lv_obj_add_flag(label,LV_OBJ_FLAG_FLOATING);
	lv_obj_set_style_text_font(label,gui_font_small,0);
	lv_obj_align(label,LV_ALIGN_TOP_RIGHT,0,0);
	lv_obj_set_hidden(label,true);
	lv_timer_t *poll=lv_timer_create(battery_refresh,2000,label);
	if(poll){
		lv_obj_add_event_cb(label,battery_delete,LV_EVENT_DELETE,poll);
		battery_refresh(poll);
	}
#else
	(void)parent;
#endif
}

void metro_app(lv_obj_t *button,const char *id,const char *title){
	static const struct { const char *id,*icon; } apps[]={
		{"linux-simple-mass-storage","\uf287"},{"uefi-bootmenu","\uf1de"},
		{"acpi-manager","\uf2db"},{"add-ramdisk","\uf0a0"},
		{"uefi-shell","\uf120"},{"mouse-tools-menu","\uf245"},
		{"boot-linux","\uf17c"},{"regedit","\uf1b3"},
		{"serial-open","\uf1e6"},{"picture-viewer","\uf03e"},
		{"pointer-test","\uf25a"},{"screen-test","\uf108"},
		{NULL,"\uf013"}
	};
	unsigned i=0;
	while(apps[i].id&&strcmp(id,apps[i].id))i++;
	lv_obj_t *symbol=lv_label_create(button);
	lv_obj_set_style_text_font(symbol,metro_glyph,0);
	lv_label_set_text(symbol,apps[i].icon);
	lv_obj_align(symbol,LV_ALIGN_CENTER,0,-gui_font_small->line_height);
	lv_obj_t *caption=lv_label_create(button);
	lv_obj_set_width(caption,lv_pct(92));
	lv_obj_set_style_text_font(caption,gui_font_small,0);
	lv_label_set_text(caption,title);
	lv_obj_align(caption,LV_ALIGN_BOTTOM_MID,0,-8);
}
