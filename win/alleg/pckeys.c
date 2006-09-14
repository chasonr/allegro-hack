
/*      SCCS Id: @(#)pckeys.c    3.3     96/05/11                 */
/* Copyright (c) NetHack PC Development Team 1996                 */
/* NetHack may be freely redistributed.  See license for details. */

/*
 *  MSDOS tile-specific key handling.
 */

#include "hack.h"

#ifdef MSDOS
# ifdef USE_TILES
#include "wintty.h" 
#include "pcvideo.h"

boolean FDECL(pckeys, (unsigned char, unsigned char));

extern struct WinDesc *wins[MAXWIN];    /* from wintty.c */
extern boolean inmap;                   /* from video.c */

#define SHIFT           (0x1 | 0x2)
#define CTRL            0x4
#define ALT             0x8

/*
 * Check for special interface manipulation keys.
 * Returns TRUE if the scan code triggered something.
 *
 */
boolean
pckeys(scancode, shift)
unsigned char scancode;
unsigned char shift;
{
   boolean opening_dialog;

   opening_dialog = pl_character[0] ? FALSE : TRUE;

#  ifdef SIMULATE_CURSOR
    switch(scancode) {
        case 0x3d:      /* F3 = toggle cursor type */
#ifdef ALLEG_FX
                cycleHUD();  /* Cycle HUD mode on Allegro */
#else

                HideCursor();
                cursor_type += 1;
                if (cursor_type >= NUM_CURSOR_TYPES) cursor_type = 0;
                DrawCursor();
                break;
#endif /* ALLEG_FX */
#  endif /* SIMULATE_CURSOR */
#ifdef ALLEG_FX
        case 0x76:      /* Control-page_down = scroll vertically downwards*/
                if ((shift & CTRL) && iflags.tile_view && !opening_dialog)
                        vga_userpan(3);
                break;
        case 0x84:      /* Control-page_up = scroll vertically upwards*/
                if ((shift & CTRL) && iflags.tile_view && !opening_dialog)
                        vga_userpan(2);
                break;
#endif
        case 0x74:      /* Control-right_arrow = scroll horizontal to right */
                if ((shift & CTRL) && iflags.tile_view && !opening_dialog)
                        vga_userpan(1);
                break;

        case 0x73:      /* Control-left_arrow = scroll horizontal to left */
                if ((shift & CTRL) && iflags.tile_view && !opening_dialog)
                        vga_userpan(0);
                break;
        case 0x3E:      /* F4 = toggle overview mode */
                if (iflags.tile_view && 
                    !opening_dialog
#ifdef REINCARNATION
#ifndef ALLEG_FX
                                && !Is_rogue_level(&u.uz)
#endif
#endif
                                                        ) {
                        iflags.traditional_view = FALSE;
                        vga_overview(iflags.over_view ? FALSE : TRUE);
                        vga_refresh();
                }
                break;
        case 0x3F:      /* F5 = toggle traditional mode */
                if (iflags.tile_view &&
                    !opening_dialog
#ifdef REINCARNATION
                                && !Is_rogue_level(&u.uz)
#endif
                                                        ) {
                        iflags.over_view = FALSE;
                        vga_traditional(iflags.traditional_view ? FALSE : TRUE);
                        vga_refresh();
                }
                break;
#ifdef ALLEG_FX
        case 0x40:
                vga_screendump();
                break;
#endif
        default:
                return FALSE;
    }
    return TRUE;
}
# endif /* USE_TILES */
#endif /* MSDOS */

/*pckeys.c*/

