
/*   SCCS Id: @(#)tile2bin.c   3.3     95/01/26                     */
/*   Copyright (c) NetHack PC Development Team 1993, 1994, 1995     */
/*   NetHack may be freely redistributed.  See license for details. */

/*
 * Edit History:
 *
 *      Initial Creation                        M.Allison       93/10/21
 *      ifndef MONITOR_HEAP for heaputil.c      P.Winner        94/03/12
 *      added Borland C _stklen variable        Y.Sapir         94/05/01
 *      fixed to use text tiles from win/share  M.Allison       95/01/31
 *
 */

#ifndef INDEX
#define alleg_mouse_unused
#define alleg_timer_unused
#define alleg_keyboard_unused
#define alleg_joystick_unused
#define alleg_sound_unused
#define alleg_gui_unused
#define alleg_datafile_unused

#include <allegro.h>
#endif
#include "hack.h"
#include "pcvideo.h"
#include "tile.h"
#include "pctiles.h"

#include <ctype.h>
#include <dos.h>
#ifndef MONITOR_HEAP
#include <stdlib.h>
#endif
#include <time.h>

extern char *FDECL(tilename, (int, int));

int num_colors;
pixel pixels[TILE_Y][TILE_X];
struct tibhdr_struct tibheader;

char *tilefiles[] = {   "../win/share/monsters.txt",
                        "../win/share/objects.txt",
                        "../win/share/other.txt"};

int tilecount;
int filenum;
int paletteflag;

#define TRANS_COLOR 0xff00ff

#ifndef INDEX

void
make_bitmap(pixels, tilecount, trans, filename)
pixel (*pixels)[16];
int tilecount;
int trans;
char *filename;
{
        int i, j, x, y;
        long color, color2;
        char cmd[60];
        BITMAP *tilebmp;

        tilebmp = create_bitmap(32, 32);

        color2 = 0L;
        color2 |= 108;
        color2 |= (108) << 8;
        color2 |= (71) << 16;

        /* load the origional tile */

        for (j = 0; j < 16; j++) {
                for (i = 0; i < 16; i++) 
                {
                        color = 0L;
                        color |= (pixels[j][i].b & 0x0000ff);
                        color |= (pixels[j][i].g & 0x0000ff) << 8;
                        color |= (pixels[j][i].r & 0x0000ff) << 16;
                        putpixel(tilebmp, i*2, j*2, color);
                        putpixel(tilebmp, 1+i*2, j*2, color);
                        putpixel(tilebmp, i*2, 1+j*2, color);
                        putpixel(tilebmp, 1+i*2, 1+j*2, color);
                }
        }

        drawing_mode(DRAW_MODE_TRANS, tilebmp, 0, 0);
        set_trans_blender(255, 255, 255, 127);

        for(y = 0; y < 32; y++)
                for(x = 1; x < 32; x += 2)
                {
                        color=getpixel(tilebmp, min(x+1,30),y);
                        putpixel(tilebmp, x, y, color);
                }
        /* interpolate horizontal lines */

        for(x = 0; x < 32; x++)
                for(y = 1; y < 32; y += 2)
                {
                        color = getpixel(tilebmp, x, min(y+1,30));
                        putpixel(tilebmp, x, y, color);
                }


        drawing_mode(DRAW_MODE_SOLID, tilebmp, 0, 0);

        if(trans)
        {
                if(getpixel(tilebmp, 0, 0) == color2)
                        floodfill(tilebmp,0,0, TRANS_COLOR);
                if(getpixel(tilebmp, 0, 31) == color2)
                        floodfill(tilebmp,0,31, TRANS_COLOR);
                if(getpixel(tilebmp, 31, 0) == color2)
                        floodfill(tilebmp,31,0, TRANS_COLOR);
                if(getpixel(tilebmp, 31, 31) == color2)
                        floodfill(tilebmp,31,31, TRANS_COLOR);
        }

        save_bitmap(filename, tilebmp, 0);
        destroy_bitmap(tilebmp);

}
#endif



int
main(argc, argv)
int argc;
char *argv[];
{
        int i;
        struct tm *newtime;
        time_t aclock;
        char *paletteptr;
        char cmd2[60];
        char cmd3[80];
        char filename[60];

        if (argc != 1) {
                Fprintf(stderr, "usage: tile2bin (from the util directory)\n");
                exit(EXIT_FAILURE);
        }

        set_color_depth(24);

        time(&aclock);
        newtime = localtime(&aclock);
#ifdef INDEX
        sprintf(cmd2, "del index");
        sprintf(cmd3,"cmd /C \"%s\"",cmd2);
        system(cmd3);
#endif
        tilecount = 0;
        paletteflag = 0;        
        filenum = 0;
        while (filenum < 3) {
                int index = 0;

                if (!fopen_text_file(tilefiles[filenum], RDTMODE)) {
                        Fprintf(stderr,
                         "usage: tile2bin (from the util or src directory)\n");
                        exit(EXIT_FAILURE);
                }
                num_colors = colorsinmap;
                if (num_colors > 62) {
                        Fprintf(stderr, "too many colors (%d)\n", num_colors);
                        exit(EXIT_FAILURE);
                }

                if (!paletteflag) {
                        paletteptr = tibheader.palette;
                        for (i = 0; i < num_colors; i++) {
                                *paletteptr++ = ColorMap[CM_RED][i],
                                *paletteptr++ = ColorMap[CM_GREEN][i],
                                *paletteptr++ = ColorMap[CM_BLUE][i];
                        }
                        paletteflag++;
                }

                while (read_text_tile(pixels)) {
                        sprintf(filename, "%c%03d%s", 
                                (!filenum) ? 'm' : (filenum == 1) ? 'o' : 'e',
                                index, ".bmp");
#ifdef INDEX
#if 0
                        sprintf(cmd2, "echo %04d (%s) : %s >> index", 
                                tilecount, tilename(filenum+1,index), 
                                filename);  
                        system(cmd2);
#endif
                        Fprintf(stdout, "%04d (%s) : %s\n", 
                                tilecount, tilename(filenum+1,index), 
                                filename);

#else
                                make_bitmap(pixels, tilecount, filenum < 2
                                            ,filename);
#endif

                        tilecount++;     
                        index++;
                }

#ifdef INDEX
        switch(filenum)
        {
            case 0:
                sprintf(cmd2, "echo #define NUMBER_OF_MONS %d > allegfx.h", 
                        tilecount);
                break;
            case 1:
                sprintf(cmd2, "echo #define NUMBER_OF_OBJS %d >> allegfx.h", 
                        tilecount);
                break;
            case 2:
                sprintf(cmd2, "echo #define NUMBER_OF_TILES %d >> allegfx.h", 
                        tilecount);
                break;
        }
        sprintf(cmd3,"cmd /C \"%s\"",cmd2);
        system(cmd3);
#endif

                (void) fclose_text_file();
                ++filenum;
        }

#ifdef INDEX
#if 0   /* builder must move index manually */
        sprintf(cmd2, "move index ..\\tiles");
        system(cmd2);
#endif

        sprintf(cmd2, "move allegfx.h ..\\include");
        sprintf(cmd3,"cmd /C \"%s\"",cmd2);
        system(cmd3);
#else
        sprintf(cmd2, "move *.bmp ..\\tiles");
        sprintf(cmd3,"cmd /C \"%s\"",cmd2);
        system(cmd3);
#endif
                                
        exit(EXIT_SUCCESS);
        /*NOTREACHED*/
        return 0;
}


