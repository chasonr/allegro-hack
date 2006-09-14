#ifndef ANETHACK_H

#define ANETHACK_H

#define COPYRIGHT_BANNER_D "AllegroHack v2.01 By Kelly Youngblood."

#define alleg_mouse_unused
#define alleg_timer_unused
#define alleg_keyboard_unused
#define alleg_joystick_unused
#define alleg_sound_unused
#define alleg_gui_unused
#define alleg_datafile_unused

#include "hack.h"
#include "epri.h"
#include <allegro.h>
#include "allegfx.h"

#ifdef USEAA
#include <aastr.h>
#endif

#ifdef SHORT_FILENAMES
#include "patchlev.h"
#else
#include "patchlevel.h"
#endif

#include <dos.h>
#include <ctype.h>
#include "wintty.h"

/* the datafile section of allegro.h conflicts with Nethack, but we do need 
   this one datafile function */
/* BITMAP *load_bitmap(char *filename, RGB *pal); */

/* accessory functions */
#include "alnames.h"

/* As Allegro works only with the DJGPP compiler, overlay support and
   support for non-DJGPP compilers isn't needed. */

/* prototypes */
void vga_xputc(char, int);
void vga_redrawmap(boolean);
void vga_WriteChar(int, int, int, int);
void vga_DrawCursor();
int alleg_swallowed(int,int);
int draw_swallowed(BITMAP*,int,int);
void FDECL(vga_gotoloc, (int,int));  /* This should be made a macro */
void NDECL(vga_backsp);
STATIC_DCL void FDECL(vga_scrollmap,(BOOLEAN_P));
void FDECL(vga_cliparound,(int,int));  
STATIC_DCL void NDECL(positionbar);
       BITMAP* subst_obj(struct obj*, register int, boolean);
inline BITMAP* grayscale(BITMAP *);
inline BITMAP* tint_sprite(BITMAP *, long);
       void    draw_gray_sprite(BITMAP *, BITMAP *, int, int);
inline void    tinted_blit(BITMAP *, BITMAP *, int, int, int, int, int, int, long, int);
       BITMAP* mosaic(BITMAP *, int);
inline void    mosaic_blit(BITMAP *, BITMAP *, int, int, int, int, int, int, int);
       BITMAP* blur(BITMAP *, int);
inline void    blur_blit(BITMAP *, BITMAP *, int, int, int, int, int, int, int);
       BITMAP* subst_mon(int, int, int, int);
       BITMAP* getptile(int, int, int, int);

/* Settings */
extern int NEARDATA allegro_gamma;
extern int NEARDATA video_mode;
extern int NEARDATA smoothing;
extern int NEARDATA hud_setting;
extern int NEARDATA fx_delay;
extern int NEARDATA COLORDEPTH;
extern int NEARDATA X_RES;
extern int NEARDATA Y_RES;
extern int NEARDATA Y_HEIGHT;
extern int NEARDATA ATTRIB_VGA_NORMAL;
extern int NEARDATA ATTRIB_VGA_INTENSE;
extern int NEARDATA ATTRIB_STATUS;
extern int NEARDATA scroll_lim;
extern int NEARDATA need_update;
extern int NEARDATA no_update;
extern int NEARDATA did_update;
extern int NEARDATA tiles_loaded;
extern int NEARDATA player_dead;
extern int NEARDATA fancy_meters;
extern int NEARDATA faded_out;
extern int NEARDATA hallu_counter;
extern int NEARDATA fonts_top;
extern int NEARDATA fonts_bot;

/* Global Variables */ 
extern int clipx, clipxmax;        /* current clipping column from wintty.c */
extern boolean clipping;        /* clipping on? from wintty.c */
extern int curcol,currow;        /* current column and row        */
extern int g_attribute;
extern int attrib_text_normal;        /* text mode normal attribute */
extern int attrib_gr_normal;        /* graphics mode normal attribute */
extern int attrib_text_intense;        /* text mode intense attribute */
extern int attrib_gr_intense;        /* graphics mode intense attribute */
extern boolean inmap;                /* in the map window */
extern short glyph2tile[MAX_GLYPH];
long colorpal[16];
int clipwinx, clipwiny;

BITMAP *subscreen;
BITMAP *minimap;
BITMAP *under_cursor;
BITMAP *cursorbmp;
BITMAP *ovcursor;
BITMAP *errorbmp;
BITMAP *pet_mark;
BITMAP *statuebuf;
BITMAP *tilecache[NUMBER_OF_TILES];
BITMAP *explosions[10];
BITMAP *auras[NUM_AURAS][28];
BITMAP *hudwidgets[4];
BITMAP *mapwidgets[3];
BITMAP *background;

#define ON32  0 
#define OFF32 1
#define ON16  2
#define OFF16 3

#define MW_U    0
#define MW_UP   1
#define MW_DOWN 2

#define co_num()    (X_RES/FONTX)

#ifdef USEAA
#define f_stretch_blit          aa_stretch_blit
#define f_stretch_sprite        aa_stretch_sprite
#else
#define f_stretch_blit          stretch_blit
#define f_stretch_sprite        stretch_sprite
#endif

#define vga_text_noscale(s,x,y,color) textout(screen, font, s, x, y, color)
#define vga_text(s,x,y,color)         textout(screen, font, s, x, y, color)

#define greyscale(b)            grayscale(b)

#define glyph2bitmap(g)         tilecache[glyph2tile[g]]

#define BACKGROUND_VGA_COLOR    colorpal[8]

#define TILEDIR "tiles\\"
#define EXT     ".bmp"
#define TILESZ     32
/* not ready for variable size fonts or tiles yet, another hope for 2.0 */
#if 0
int FONTX = 8;
int FONTY = 16;
#else
#define FONTX 8
#define FONTY 16
#endif

#define getutile() getptile(u.umonnum, Race_switch ,flags.female, u.ualign.type)

#define TRANS_COLOR makecol(255,0,255)

#endif /* ANETHACK_H */

