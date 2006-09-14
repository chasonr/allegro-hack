#include "anethack.h"

void
nh_draw_sprite(dest, sprite, xoff, yoff, xscale, yscale, alpha)
register BITMAP *dest;
register BITMAP *sprite;
int xoff, yoff, xscale, yscale, alpha;
{
    if(!alpha)
    {
        if(xscale == sprite->w && yscale == sprite->h)
            draw_sprite(dest, sprite, xoff, yoff);
        else
            f_stretch_sprite(dest, sprite, xoff, yoff, xscale, yscale);
    }
    else
    {
        set_trans_blender(255,255,255,alpha);
        if(xscale == sprite->w && yscale == sprite->h)
            draw_trans_sprite(dest, sprite, xoff, yoff);
        else /* oh fsck, Allegro has no transparent scaled sprite function */
        {
            register BITMAP *buffer = create_bitmap(xscale,yscale);
            clear_to_color(buffer, TRANS_COLOR);
            f_stretch_sprite(buffer, sprite, 0, 0, xscale, yscale);
            draw_trans_sprite(dest, buffer, xoff, yoff);
            destroy_bitmap(buffer);
        }
    }
}

inline BITMAP*
grayscale(colorimg)
BITMAP *colorimg;
{
        BITMAP *greyimg=create_bitmap(colorimg->w, colorimg->h);
        int x,y;
        long color;
        long gray;
        int r, g, b;

        for(y = 0; y < colorimg->h; y++)
            for(x = 0; x < colorimg->w; x++)
            {
                color = getpixel(colorimg, x, y);
                r = getr(color);
                g = getg(color);
                b = getb(color);
                if(r == 255 && g == 0 && b == 255) 
                        putpixel(greyimg, x, y, color);
                else
                {
                        gray = (r+g+b)/3;
                        gray /= 2;
                        gray += 64;
                        putpixel(greyimg, x, y, makecol(gray, gray, gray));
                }

            }
        
        return(greyimg);
}


inline BITMAP*
tint_sprite(colorimg, tcolor)
BITMAP *colorimg;
long tcolor;
{
        BITMAP *newimg=create_bitmap(colorimg->w, colorimg->h);
        register int x,y;
        long ocolor;
        long ncolor;
        int r2 = getr(tcolor);
        int g2 = getg(tcolor);
        int b2 = getb(tcolor);
        int r,g,b;

        for(y = 0; y < colorimg->h; y++)
            for(x = 0; x < colorimg->w; x++)
            {
                ocolor = getpixel(colorimg, x, y);
                r = getr(ocolor);
                g = getg(ocolor);
                b = getb(ocolor);
                if(r == 255 && g == 0 && b == 255) 
                        putpixel(newimg, x, y, ocolor);
                else
                {
                        r = (3*r+r2)/4;
                        g = (3*g+g2)/4;
                        b = (3*b+b2)/4;
                        putpixel(newimg, x, y, makecol(r, g, b));
                }

            }
        
        return(newimg);
}





void
draw_gray_sprite(dest, sprite, x, y)
BITMAP *dest;
BITMAP *sprite;
int x,y;
{
        BITMAP *gray_sprite = grayscale(sprite);

        draw_sprite(dest, gray_sprite, x, y);
        destroy_bitmap(gray_sprite);
}

inline void
tinted_blit(source, dest, source_x, source_y, dest_x, dest_y,
            width, height, color, alpha)
BITMAP *source;
BITMAP *dest;
int source_x,source_y,dest_x,dest_y,width,height;
long color;
int alpha;
{
        BITMAP *buffer = create_bitmap(width,height);

        blit(source, buffer, source_x, source_y, 0, 0, width, height);

        drawing_mode(DRAW_MODE_TRANS, buffer, 0, 0);
        set_trans_blender(255,255,255,alpha);
        rectfill(buffer, 0, 0, width, height, color);
        drawing_mode(DRAW_MODE_SOLID, buffer, 0, 0);

        blit(buffer, dest, 0, 0, dest_x, dest_y, width, height);
        destroy_bitmap(buffer);
}

BITMAP* mosaic(bitmap,factor)
BITMAP *bitmap;
int factor;
{
        int small_w, small_h;
        int width = bitmap->w;
        int height = bitmap->h;
        BITMAP *smallimg;
        BITMAP *final = create_bitmap(width, height);

        small_w = width/factor;
        small_h = height/factor;

        smallimg = create_bitmap(small_w, small_h);

        f_stretch_blit(bitmap, smallimg, 0, 0,
                     width, height, 0, 0, small_w, small_h);
                       
        stretch_blit(smallimg, final, 0, 0, small_w, small_h,
                     0, 0, width, height);

        destroy_bitmap(smallimg);

        return(final);
}

inline void
mosaic_blit(source, dest, source_x, source_y, dest_x, dest_y,
            width, height, factor)
BITMAP *source;
BITMAP *dest;
int source_x,source_y,dest_x,dest_y,width,height;
int factor;
{
        BITMAP *buffer = create_bitmap(width,height);
        BITMAP *buffer2;

        blit(source, buffer, source_x, source_y, 0, 0, width, height);

        buffer2 = mosaic(buffer, factor);

        blit(buffer2, dest, 0, 0, dest_x, dest_y, width, height);

        destroy_bitmap(buffer);
        destroy_bitmap(buffer2);

}


BITMAP* blur(bitmap,factor)
BITMAP *bitmap;
int factor;
{
        int small_w, small_h;
        int width = bitmap->w;
        int height = bitmap->h;
        BITMAP *smallimg;
        BITMAP *final = create_bitmap(width, height);

        small_w = width/factor;
        small_h = height/factor;

        smallimg = create_bitmap(small_w, small_h);

        f_stretch_blit(bitmap, smallimg, 0, 0,
                     width, height, 0, 0, small_w, small_h);
                       
        f_stretch_blit(smallimg, final, 0, 0, small_w, small_h,
                     0, 0, width, height);

        destroy_bitmap(smallimg);

        return(final);
}

inline void
blur_blit(source, dest, source_x, source_y, dest_x, dest_y,
            width, height, factor)
BITMAP *source;
BITMAP *dest;
int source_x,source_y,dest_x,dest_y,width,height;
int factor;
{
        BITMAP *buffer = create_bitmap(width,height);
        BITMAP *buffer2;

        blit(source, buffer, source_x, source_y, 0, 0, width, height);

        buffer2 = blur(buffer, factor);

        blit(buffer2, dest, 0, 0, dest_x, dest_y, width, height);

        destroy_bitmap(buffer);
        destroy_bitmap(buffer2);

}

/* ##################################################################### */
/* Let the special effects begin. */
void
delayfx()
{
        int i;
        for(i = 0; i < fx_delay; i++)
                vsync();
}

void
cleanup_explosions()
{
        no_update = 0;
        need_update = 1;
        vga_redrawmap(1);
}

#define maxof4(a,b,c,d) max(max(a,b),max(c,d))

/* Integer square root function without using floating point. */
static int
lsqrt(val)
long val;
{
    long rt = 0;
    long odd = 1;
    while(val >= odd) {
        val = val-odd;
        odd = odd+2;
        rt = rt + 1;
    }
    return rt;
}

BITMAP *portal_buf;

void
nh_fade_in(portal)
int portal;
{
        int factor = 64;
        BITMAP *buffer = create_bitmap(X_RES, Y_HEIGHT);
        BITMAP *buffer2;
        draw_screen_to(buffer,0,1);

    if(portal)
    {
        long radius;
        long maxrad = lsqrt(X_RES*X_RES + Y_HEIGHT*Y_HEIGHT)/2;

        for(radius = 0; radius < maxrad; radius += X_RES/100)
        {
                circlefill(portal_buf, X_RES/2, Y_HEIGHT/2, 
                           radius, makecol(255,0,255));
                draw_screen_to(buffer,0,0);
                masked_blit(portal_buf, buffer, 0, 0, 0, 0, X_RES, Y_HEIGHT);   
                blit(buffer, screen, 0, 0, 0, FONTY, X_RES, Y_HEIGHT);   
        }

        destroy_bitmap(portal_buf);
    }
    else
        while(factor > 1)
        {
                buffer2 = mosaic(buffer, factor);
                blit(buffer2, screen, 0, 0, 0, FONTY, X_RES, Y_HEIGHT);   
                destroy_bitmap(buffer2);
                delayfx();
                factor-=3;
        }

        destroy_bitmap(buffer);
        faded_out = 0;
        need_update = 1;
        vga_redrawmap(1);

}


void
nh_fade_out(portal)
int portal;
{
    int factor = 1;
    BITMAP *buffer;
    BITMAP *buffer2;

    if(portal)
    {
        portal_buf = create_bitmap(X_RES, Y_HEIGHT);
        draw_screen_to(portal_buf, 0,1);
    }
    else
    {
        buffer = create_bitmap(X_RES, Y_HEIGHT);
        draw_screen_to(buffer, 0,1);

        while(factor <= 64)
        {
                buffer2 = mosaic(buffer, factor);
                blit(buffer2, screen, 0, 0, 0, FONTY, X_RES, Y_HEIGHT);   
                destroy_bitmap(buffer2);
                delayfx();
                factor+=3;
        }
        destroy_bitmap(buffer);
    }
        faded_out = 1;
}

void
fade_to_black()
{
        int pixelx = u.ux*TILESZ - clipwinx - TILESZ + 16;
        int pixely = u.uy*TILESZ - clipwiny + TILESZ + 16;
        BITMAP *circlebmp = create_bitmap(X_RES, Y_HEIGHT);
        int i;
        long start_rad, incr, rt, odd;

        no_update = 0;

        if(iflags.over_view)
                vga_overview(0);

        /* use the furthest corner to determine the starting radius of the 
           circle */
        start_rad = maxof4(abs(dist2(pixelx, pixely, 0, FONTY)),
                           abs(dist2(pixelx, pixely, X_RES, FONTY)), 
                           abs(dist2(pixelx, pixely, 0, Y_HEIGHT+FONTY)),
                           abs(dist2(pixelx, pixely, X_RES, Y_HEIGHT+FONTY)));

        start_rad = lsqrt(start_rad);

        if(u.uswallow && !Hallucination)
                start_rad = 64;

        start_rad += 90;
        player_dead = 1;

        incr = max(start_rad/80,1);

        for(i=start_rad; i >= 0; i-=incr)
        {
                int v,w;
                v = max(i-90,0);
                w = i;
                clear_to_color(circlebmp, makecol(255,0,255));
                circlefill(circlebmp, pixelx, pixely, 
                           w, 0);
                circlefill(circlebmp, pixelx, pixely, 
                           v, makecol(255,0,255));

                set_trans_blender(0,0,0,max(incr*2,8));
                draw_trans_sprite(screen, circlebmp, 0, FONTY); 
                delayfx();
        }
}

int
alleg_swallowed(x,y)
{
          if(iflags.over_view)
                return 0;

          draw_screen_to(screen, FONTY, 1);
          return 1;
}

int
draw_swallowed(dest,x,y)
BITMAP *dest;
int x,y;
{
        int mpixelx = x*TILESZ - clipwinx - TILESZ*2;
        int mpixely = y*TILESZ - clipwiny;
        int upixelx = x*TILESZ - clipwinx - TILESZ;
        int upixely = y*TILESZ - clipwiny + TILESZ;
        int v;
        BITMAP* utile;
        BITMAP* mtile;

        if(dest == screen)
        {
                upixely += FONTY;
                mpixely += FONTY;
        }


        set_trans_blender(0, 0, 0, 128);
        mtile = subst_mon(glyph_to_mon(mon_to_glyph(u.ustuck)), 
                          u.ustuck->female, 
                          u.ustuck->m_lev, getmalign(u.ustuck));

        utile = getutile();

        f_stretch_sprite(dest, mtile, mpixelx, mpixely, TILESZ*3, TILESZ*3);
        draw_trans_sprite(dest, utile, upixelx, upixely);       
        return 1;
}


void
alleg_aura(x,y,type)
int x,y,type;
{
        int pixelx = x*TILESZ - clipwinx - TILESZ;
        int pixely = y*TILESZ - clipwiny + FONTY + TILESZ;
        BITMAP* undersh=create_bitmap(TILESZ*2,TILESZ*2);
        BITMAP* buffer2; 
        int i;

        if(type >= NUM_AURAS)
                type = 0;

        pixelx -= TILESZ/2;
        pixely -= TILESZ/2;

        if(iflags.over_view)
                return;

        if(pixelx < 0 || pixely < 0 || 
           pixelx>X_RES || pixely > (Y_RES-3*FONTY))
                goto cleanup;

        need_update = 1;
        vga_redrawmap(1);

        blit(screen, undersh, pixelx, pixely, 0, 0, TILESZ*2, TILESZ*2);

        for(i=0; i < 28; i++)
        {

            draw_sprite(screen, undersh, pixelx, pixely);

        if(i>1)
        {
            nh_draw_sprite(screen, auras[type][i-2], pixelx, pixely,
                        TILESZ*2, TILESZ*2, 255-7*i);
        }
            nh_draw_sprite(screen, auras[type][i], pixelx, pixely,
                        TILESZ*2, TILESZ*2, 255-5*i);

            delayfx();
        }
        draw_sprite(screen, undersh, pixelx, pixely);
cleanup:
        destroy_bitmap(undersh);
}

void
spell_aura(x,y,skill)
int x,y,skill;
{
        alleg_aura(x, y, skill-P_ATTACK_SPELL);
}

void
fail_aura(x,y)
int x,y;
{
        alleg_aura(x,y, AURA_FAIL);
}

void
tech_aura(x,y)
int x,y;
{
        alleg_aura(x,y, AURA_TECH);
}

int
alleg_shield(x,y)
int x,y;
{
        alleg_aura(x,y, AURA_SHIELD);
}

void
alleg_explode(x,y,adtyp)
int x,y,adtyp;
{
        int pixelx = x*TILESZ - clipwinx - TILESZ*2;
        int pixely = y*TILESZ - clipwiny + FONTY;
        BITMAP* buffer=create_bitmap(96,96);
        BITMAP* underexp=create_bitmap(96,96);
        BITMAP* buffer2; 
        int i;

        if(iflags.over_view)
                vga_overview(0);

        if(Hallucination)
                adtyp = rn2(AD_ACID+1);

        no_update = 1;

        blit(screen, underexp, pixelx, pixely, 0, 0, 96, 96);

        for(i=40; i > 0; i-=2)
        {
            clear_to_color(buffer, makecol(255, 0, 255));
        
            f_stretch_sprite(buffer, explosions[adtyp],
                                 i, i, 96-2*i, 96-2*i);

            if(adtyp == AD_ELEC || adtyp == AD_MAGM)
            {
                buffer2=create_bitmap(96,96);  
                clear_to_color(buffer2, makecol(255, 0, 255));
                rotate_sprite(buffer2, buffer, 0, 0, itofix(rn2(256)));
                destroy_bitmap(buffer);
                buffer = buffer2;
            }

            set_trans_blender(0, 0, 0, min(255,100+4*i));
            draw_sprite(screen, underexp, pixelx, pixely);
            draw_trans_sprite(screen, buffer, pixelx, pixely);       
            draw_trans_sprite(screen, buffer, pixelx, pixely); 
            delayfx();
        }
/*        draw_sprite(screen, underexp, pixelx, pixely); */
        destroy_bitmap(buffer);
        destroy_bitmap(underexp);

}


