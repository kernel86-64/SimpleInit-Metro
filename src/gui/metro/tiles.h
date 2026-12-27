// SPDX-License-Identifier: LGPL-3.0-or-later
// Included by bootmenu.c to keep the boot manager's event handling intact.
#include "windows.h"
static const struct metro_tile {
	const char *id,*glyph,*caption;
	uint32_t color;
	bool wide;
} metro_tiles[]={
	{"usb-mass-storage","\uf287","USB storage",0x008272,false},
	{"uefi-shell",   "\uf120","UEFI Shell",0x004E8C,false},
	{"simple-init",  "\uf009","Apps",0x744DA9,false},
	{"uefi-bootmenu","\uf1de","Boot options",0x006C92,false},
	{"reboots",      "\uf011","Power",0x303030,true},
	{"poweroff",     "\uf011","Shut down",0xA4262C,false},
	{"reboot",       "\uf021","Restart",METRO_BLUE,false},
	{"recovery",     "\uf0ad","Recovery",0x008272,false},
	{"bootloader",   "\uf019","Bootloader",0x004E8C,false},
	{"edl",          "\uf2db","EDL",0x744DA9,false},
	{"",             "\uf060","Back",0x303030,true},
	{NULL,           "\uf0a0",NULL,0x005A9E,true}
};

static void metro_tile_draw(struct bootmenu_item *bi){
	struct bootmenu *bm=bi->bm;
	const struct metro_tile *tile=metro_tiles;
	while(tile->id&&strcmp(tile->id,bi->cfg.ident))tile++;
	char *path=NULL;
	if(bi->cfg.mode==BOOT_EFI||bi->cfg.mode==BOOT_UEFI_OPTION)
		path=confd_get_string_base(bi->cfg.key,"efi_file",NULL);
	bool windows=metro_windows_entry(bi->cfg.desc,path);
	if(path)free(path);
	bool primary=windows&&!bm->folder[0]&&bm->def&&!strcmp(bm->def,bi->cfg.ident);
	uint32_t color=primary?METRO_BLUE:tile->color;
	bool wide=tile->wide||gui_w<400;
	lv_obj_t *btn=bi->btn;
	int gap=gui_w>=700?12:8;
	int row=LV_MAX(108,(gui_h-(gui_h>=1000?324:240)-3*gap)/4);
	lv_obj_set_size(btn,wide?lv_pct(100):bm->bw,primary?row+row/3:wide?row*2/3:row);
	lv_obj_set_style_pad_all(btn,0,0);
	lv_obj_set_style_radius(btn,0,0);
	lv_obj_set_style_bg_opa(btn,LV_OPA_COVER,0);
	lv_obj_set_style_bg_color(btn,lv_color_hex(color),0);
	lv_obj_set_style_bg_color(btn,lv_color_darken(lv_color_hex(color),LV_OPA_30),LV_STATE_PRESSED);
	lv_obj_set_style_border_width(btn,3,0);
	lv_obj_set_style_border_opa(btn,LV_OPA_TRANSP,0);
	lv_obj_set_style_border_color(btn,lv_color_white(),LV_STATE_FOCUSED);
	lv_obj_set_style_border_opa(btn,LV_OPA_COVER,LV_STATE_FOCUSED);
	lv_obj_set_style_outline_width(btn,0,LV_STATE_FOCUSED);
	lv_obj_set_style_outline_width(btn,0,LV_STATE_FOCUS_KEY);
	lv_obj_set_style_text_color(btn,lv_color_white(),0);
	bi->img=lv_label_create(btn);
	lv_label_set_text(bi->img,windows?"\uf17a":tile->glyph);
	lv_obj_set_style_text_font(bi->img,wide&&!primary?gui_font:metro_glyph,0);
	lv_obj_align(bi->img,wide?LV_ALIGN_LEFT_MID:LV_ALIGN_CENTER,wide?gap*3:0,wide?0:-gui_font_size/2);
	bi->title=lv_label_create(btn);
	lv_label_set_text(bi->title,!windows&&tile->caption?_(tile->caption):bi->cfg.desc);
	int offset=primary?metro_glyph->line_height+gap*4:wide?gui_font->line_height+gap*4:gap;
	lv_obj_set_style_text_font(bi->title,wide?metro_title:metro_caption,0);
	lv_label_set_long_mode(bi->title,bm->lm);
	lv_obj_set_width(bi->title,(wide?lv_obj_get_content_width(bm->page):bm->bw)-offset-2*gap-6);
	char *source=wide&&bi->cfg.mode==BOOT_EFI?
		confd_get_string_base(bi->cfg.key,"storage_source",NULL):NULL;
	int spacing=(metro_caption->line_height+gap)/2;
	lv_obj_align(bi->title,wide?LV_ALIGN_LEFT_MID:LV_ALIGN_BOTTOM_LEFT,offset,wide?(source?-spacing:0):-gap);
	if(source){
		lv_obj_t *medium=lv_label_create(btn);
		lv_label_set_text(medium,source);
		lv_obj_set_style_text_font(medium,metro_caption,0);
		lv_obj_set_style_text_color(medium,lv_color_hex(0xD8E8F8),0);
		lv_obj_align(medium,LV_ALIGN_LEFT_MID,offset,(metro_title->line_height+gap)/2);
		free(source);
	}
	bi->chk=lv_label_create(btn);
	lv_label_set_text(bi->chk,LV_SYMBOL_OK);
	lv_obj_align(bi->chk,LV_ALIGN_TOP_RIGHT,-gap,gap);
	lv_obj_set_hidden(bi->chk,true);
}
