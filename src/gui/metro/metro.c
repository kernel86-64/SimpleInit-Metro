// SPDX-License-Identifier: LGPL-3.0-or-later
#include "metro.h"
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "gui/font.h"
#include "gui/tools.h"
#ifdef EXYNOS_SIMPLE_INIT
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include "ExynosCharger.h"
#endif

const lv_font_t *metro_heading, *metro_title, *metro_caption, *metro_status_font, *metro_glyph;

static const lv_font_t *face(char *file,int size,const lv_font_t *fallback){
	lv_font_t *font=lv_ft_init_rootfs(file,size,0);
	if(!font)return fallback;
	font->fallback=fallback;
	return font;
}

void metro_fonts(void){
	// Selawik (Microsoft's OFL metrically-compatible Segoe UI family) with
	// W10M/Metro weight hierarchy; original CJK/symbol fonts remain fallbacks.
	gui_font=face("/etc/selawk.ttf",gui_font_size,gui_font);
	gui_font_small=face("/etc/selawk.ttf",gui_font_size_small,gui_font_small);
	metro_heading=face("/etc/selawkl.ttf",gui_h>=1000?64:46,gui_font);
	metro_title=face("/etc/selawk.ttf",gui_h>=1000?28:21,gui_font);
	metro_caption=face("/etc/selawk.ttf",gui_h>=1000?20:15,gui_font_small);
	metro_status_font=face("/etc/selawksb.ttf",gui_h>=1000?22:15,gui_font_small);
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

int metro_status_height(void){
	return gui_h>=1000?48:32;
}

struct metro_status {
	lv_obj_t *clock;
	lv_timer_t *timer;
	int percent;
	bool plugged;
};

static void status_refresh(lv_timer_t *timer){
	struct metro_status *s=timer->user_data;
	time_t now=time(NULL);
	struct tm *t=now==(time_t)-1?NULL:localtime(&now);
	char text[8]="--:--";
	if(t)snprintf(text,sizeof(text),"%d:%02d",t->tm_hour,t->tm_min);
	if(strcmp(lv_label_get_text(s->clock),text)){
		lv_label_set_text(s->clock,text);
		// The battery follows the left edge of the variable-width clock.
		lv_obj_invalidate(lv_obj_get_parent(s->clock));
	}
#ifdef EXYNOS_SIMPLE_INIT
	static EFI_GUID guid=EXYNOS_CHARGER_PROTOCOL_GUID;
	EXYNOS_CHARGER_PROTOCOL *charger;
	EXYNOS_CHARGER_STATE state;
	int percent=-1;
	bool plugged=false;
	if(!EFI_ERROR(gBS->LocateProtocol(&guid,NULL,(VOID**)&charger))&&
	   !EFI_ERROR(charger->GetState(charger,&state))&&state.Millivolts){
		percent=LV_MIN(state.Percent,100);
		plugged=state.UsbType!=0||state.Charging;
	}
	if(s->percent!=percent||s->plugged!=plugged){
		s->percent=percent;
		s->plugged=plugged;
		lv_obj_invalidate(lv_obj_get_parent(s->clock));
	}
#endif
}

static void status_delete(lv_event_t *event){
	struct metro_status *s=lv_event_get_user_data(event);
	if(s->timer)lv_timer_del(s->timer);
	free(s);
}

// Battery and plug in a 32-pixel coordinate system, scaled for the N7000.
static void status_draw(lv_event_t *event){
	struct metro_status *s=lv_event_get_user_data(event);
	lv_draw_ctx_t *ctx=lv_event_get_draw_ctx(event);
	lv_area_t clock;
	lv_obj_get_coords(s->clock,&clock);
	int h=metro_status_height();
	int x=clock.x1-44*h/32,y=(clock.y1+clock.y2+1)/2-6*h/32;
	lv_draw_rect_dsc_t ink;
	lv_draw_rect_dsc_init(&ink);
	ink.bg_color=lv_color_hex(0xE2F1F4);
	ink.bg_opa=LV_OPA_COVER;
#define RECT(a,b,w,k) do { \
	lv_area_t area={x+(a)*h/32,y+(b)*h/32,x+((a)+(w))*h/32-1,y+((b)+(k))*h/32-1}; \
	lv_draw_rect(ctx,&ink,&area); \
} while(0)
	RECT(23,0,1,12);
	RECT(24,5,1,2);
	if(s->plugged){
		// The plug stem doubles as the left edge of the battery.
		RECT(-2,-2,1,2);
		RECT(1,-2,1,2);
		RECT(-3,0,6,1);
		RECT(-3,1,1,3);
		RECT(2,1,1,3);
		RECT(-2,4,1,1);
		RECT(1,4,1,1);
		RECT(-1,5,2,1);
		RECT(0,6,1,6);
		RECT(4,0,19,1);
		RECT(2,11,21,1);
	}else{
		RECT(0,0,23,1);
		RECT(0,11,23,1);
		RECT(0,1,1,10);
	}
	if(s->percent<0){RECT(9,5,6,2);}
	else if(s->percent){
		int fill=LV_MAX(1,(s->percent+2)/5);
		if(s->plugged){
			// Leave a one-pixel gap around the curved plug.
			RECT(2,6,fill,4);
			if(fill>1){RECT(3,5,fill-1,1);}
			if(fill>2){RECT(4,2,fill-2,3);}
		}else{RECT(2,2,fill,8);}
	}
#undef RECT
}

lv_obj_t *metro_status_bar(lv_obj_t *parent){
	lv_obj_t *bar=lv_obj_create(parent);
	lv_obj_remove_style_all(bar);
	lv_obj_clear_flag(bar,LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_add_flag(bar,LV_OBJ_FLAG_FLOATING);
	lv_obj_set_size(bar,gui_w,metro_status_height());
	lv_obj_align(bar,LV_ALIGN_TOP_MID,0,0);
	lv_obj_set_style_bg_opa(bar,LV_OPA_COVER,0);
	lv_obj_set_style_bg_color(bar,lv_color_black(),0);
	struct metro_status *s=calloc(1,sizeof(*s));
	if(!s)return bar;
	s->percent=-1;
	s->clock=lv_label_create(bar);
	lv_obj_set_style_text_font(s->clock,metro_status_font,0);
	lv_obj_set_style_text_color(s->clock,lv_color_hex(0xE2F1F4),0);
	lv_label_set_text(s->clock,"--:--");
	lv_obj_align(s->clock,LV_ALIGN_RIGHT_MID,-metro_status_height()/2,0);
	lv_obj_add_event_cb(bar,status_draw,LV_EVENT_DRAW_MAIN,s);
	lv_obj_add_event_cb(bar,status_delete,LV_EVENT_DELETE,s);
	s->timer=lv_timer_create(status_refresh,2000,s);
	if(s->timer)status_refresh(s->timer);
	return bar;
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
	lv_obj_align(symbol,LV_ALIGN_CENTER,0,-metro_caption->line_height);
	lv_obj_t *caption=lv_label_create(button);
	lv_obj_set_width(caption,lv_pct(92));
	lv_obj_set_style_text_font(caption,metro_caption,0);
	lv_label_set_text(caption,title);
	lv_obj_align(caption,LV_ALIGN_BOTTOM_MID,0,-8);
}
