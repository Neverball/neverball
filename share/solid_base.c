/*
 * Copyright (C) 2003 Robert Kooima
 *
 * NEVERBALL is  free software; you can redistribute  it and/or modify
 * it under the  terms of the GNU General  Public License as published
 * by the Free  Software Foundation; either version 2  of the License,
 * or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT  ANY  WARRANTY;  without   even  the  implied  warranty  of
 * MERCHANTABILITY or  FITNESS FOR A PARTICULAR PURPOSE.   See the GNU
 * General Public License for more details.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "solid_base.h"
#include "base_config.h"
#include "binary.h"
#include "common.h"
#include "fs.h"
#include "vec3.h"

enum
{
    SOL_VERSION_1_5 = 6,
    SOL_VERSION_1_6 = 7,
    SOL_VERSION_2017_09 = 8,
    SOL_VERSION_2024_04 = 9,
    SOL_VERSION_2024_05 = 10,
};

#define SOL_VERSION_MIN  SOL_VERSION_1_5
#define SOL_VERSION_CURR SOL_VERSION_2024_04

#define SOL_MAGIC (0xAF | 'S' << 8 | 'O' << 16 | 'L' << 24)

/*---------------------------------------------------------------------------*/

static int sol_version;

static int sol_file(fs_file fin)
{
    int magic;
    int version;

    magic   = get_index(fin);
    version = get_index(fin);

    if (magic != SOL_MAGIC || (version < SOL_VERSION_MIN ||
                               version > SOL_VERSION_CURR))
        return 0;

    sol_version = version;

    return 1;
}

static void sol_load_mtrl(fs_file fin, struct b_mtrl *mp)
{
    get_array(fin, mp->d, 4);
    get_array(fin, mp->a, 4);
    get_array(fin, mp->s, 4);
    get_array(fin, mp->e, 4);
    get_array(fin, mp->h, 1);

    mp->fl = get_index(fin);

    fs_read(mp->f, PATHMAX, fin);

    if (sol_version >= SOL_VERSION_1_6)
    {
        if (mp->fl & M_ALPHA_TEST)
        {
            mp->alpha_func = get_index(fin);
            mp->alpha_ref  = get_float(fin);
        }
    }

    /* Convert 1.5.4 material flags. */

    if (sol_version == SOL_VERSION_1_5)
    {
        static const int flags[][2] = {
            { 1, M_SHADOWED },
            { 2, M_TRANSPARENT },
            { 4, M_REFLECTIVE | M_SHADOWED },
            { 8, M_ENVIRONMENT },
            { 16, M_ADDITIVE },
            { 32, M_CLAMP_S | M_CLAMP_T },
            { 64, M_DECAL | M_SHADOWED },
            { 128, M_TWO_SIDED }
        };

        if (mp->fl)
        {
            int i, f;

            for (f = 0, i = 0; i < ARRAYSIZE(flags); i++)
                if (mp->fl & flags[i][0])
                    f |= flags[i][1];

            mp->fl = f;
        }
        else
        {
            /* Must be "mtrl/invisible". */

            mp->fl = M_TRANSPARENT;
            mp->d[3] = 0.0f;
        }
    }

    /* Clamp particle textures to edge. */

    if (mp->fl & M_PARTICLE)
        mp->fl |= M_CLAMP_S | M_CLAMP_T;
}

static void sol_load_vert(fs_file fin, struct b_vert *vp)
{
    get_array(fin, vp->p, 3);
}

static void sol_load_edge(fs_file fin, struct b_edge *ep)
{
    ep->vi = get_index(fin);
    ep->vj = get_index(fin);
}

static void sol_load_side(fs_file fin, struct b_side *sp)
{
    get_array(fin, sp->n, 3);

    sp->d = get_float(fin);
}

static void sol_load_texc(fs_file fin, struct b_texc *tp)
{
    get_array(fin, tp->u, 2);
}

static void sol_load_offs(fs_file fin, struct b_offs *op)
{
    op->ti = get_index(fin);
    op->si = get_index(fin);
    op->vi = get_index(fin);
}

static void sol_load_geom(fs_file fin, struct b_geom *gp, struct s_base *fp)
{
    gp->mi = get_index(fin);

    if (sol_version >= SOL_VERSION_1_6)
    {
        gp->oi = get_index(fin);
        gp->oj = get_index(fin);
        gp->ok = get_index(fin);
    }
    else
    {
        struct b_offs ov[3];
        int i, j, iv[3], oc;
        void *p;

        oc = 0;

        for (i = 0; i < 3; i++)
        {
            ov[i].ti = get_index(fin);
            ov[i].si = get_index(fin);
            ov[i].vi = get_index(fin);

            iv[i] = -1;

            for (j = 0; j < fp->oc; j++)
                if (ov[i].ti == fp->ov[j].ti &&
                    ov[i].si == fp->ov[j].si &&
                    ov[i].vi == fp->ov[j].vi)
                {
                    iv[i] = j;
                    break;
                }

            if (j == fp->oc)
                oc++;
        }

        if (oc)
        {
            if ((p = realloc(fp->ov, sizeof (struct b_offs) * (fp->oc + oc))))
            {
                fp->ov = p;

                for (i = 0; i < 3; i++)
                    if (iv[i] < 0)
                    {
                        fp->ov[fp->oc] = ov[i];
                        iv[i] = fp->oc++;
                    }
            }
            else
            {
                for (i = 0; i < 3; i++)
                    if (iv[i] < 0)
                        iv[i] = 0;
            }
        }

        gp->oi = iv[0];
        gp->oj = iv[1];
        gp->ok = iv[2];
    }
}

static void sol_load_lump(fs_file fin, struct b_lump *lp)
{
    lp->fl = get_index(fin);
    lp->v0 = get_index(fin);
    lp->vc = get_index(fin);
    lp->e0 = get_index(fin);
    lp->ec = get_index(fin);
    lp->g0 = get_index(fin);
    lp->gc = get_index(fin);
    lp->s0 = get_index(fin);
    lp->sc = get_index(fin);
}

static void sol_load_node(fs_file fin, struct b_node *np)
{
    np->si = get_index(fin);
    np->ni = get_index(fin);
    np->nj = get_index(fin);
    np->l0 = get_index(fin);
    np->lc = get_index(fin);
}

static void sol_load_path(fs_file fin, struct b_path *pp)
{
    get_array(fin, pp->p, 3);

    pp->t  = get_float(fin);
    pp->pi = get_index(fin);
    pp->f  = get_index(fin);
    pp->s  = get_index(fin);

    pp->tm = TIME_TO_MS(pp->t);
    pp->t  = MS_TO_TIME(pp->tm);

    if (sol_version >= SOL_VERSION_1_6)
        pp->fl = get_index(fin);

    pp->e[0] = 1.0f;
    pp->e[1] = 0.0f;
    pp->e[2] = 0.0f;
    pp->e[3] = 0.0f;

    if (pp->fl & P_ORIENTED)
        get_array(fin, pp->e, 4);

    if (pp->fl & P_PARENTED)
    {
        pp->p0 = get_index(fin);
        pp->p1 = get_index(fin);

        if (pp->p1 < 0)
            pp->p1 = pp->p0;
    }
    else
    {
        pp->p0 = -1;
        pp->p1 = -1;
    }
}

static void sol_load_body(fs_file fin, struct b_body *bp)
{
    bp->p0 = get_index(fin);

    if (sol_version >= SOL_VERSION_1_6)
    {
        bp->p1 = get_index(fin);

        if (bp->p1 < 0)
            bp->p1 = bp->p0;
    }
    else
        bp->p1 = bp->p0;

    bp->ni = get_index(fin);
    bp->l0 = get_index(fin);
    bp->lc = get_index(fin);
    bp->g0 = get_index(fin);
    bp->gc = get_index(fin);
}

static void sol_load_item(fs_file fin, struct b_item *hp)
{
    get_array(fin, hp->p, 3);

    hp->t = get_index(fin);
    hp->n = get_index(fin);

    if (sol_version >= SOL_VERSION_2024_04)
    {
        hp->p0 = get_index(fin);
        hp->p1 = get_index(fin);

        if (hp->p1 < 0)
            hp->p1 = hp->p0;
    }
    else
    {
        hp->p0 = -1;
        hp->p1 = -1;
    }
}

static void sol_load_goal(fs_file fin, struct b_goal *zp)
{
    get_array(fin, zp->p, 3);

    zp->r = get_float(fin);

    if (sol_version >= SOL_VERSION_2024_04)
    {
        zp->p0 = get_index(fin);
        zp->p1 = get_index(fin);

        if (zp->p1 < 0)
            zp->p1 = zp->p0;
    }
    else
    {
        zp->p0 = -1;
        zp->p1 = -1;
    }
}

static void sol_load_swch(fs_file fin, struct b_swch *xp)
{
    get_array(fin, xp->p, 3);

    xp->r  = get_float(fin);
    xp->pi = get_index(fin);
    xp->t  = get_float(fin);
    (void)   get_float(fin);
    xp->f  = get_index(fin);
    (void)   get_index(fin);
    xp->i  = get_index(fin);

    if (sol_version >= SOL_VERSION_2024_04)
    {
        xp->p0 = get_index(fin);
        xp->p1 = get_index(fin);

        if (xp->p1 < 0)
            xp->p1 = xp->p0;
    }
    else
    {
        xp->p0 = -1;
        xp->p1 = -1;
    }

    xp->tm = TIME_TO_MS(xp->t);
    xp->t = MS_TO_TIME(xp->tm);
}

static void sol_load_bill(fs_file fin, struct b_bill *rp)
{
    rp->fl = get_index(fin);
    rp->mi = get_index(fin);
    rp->t  = get_float(fin);
    rp->d  = get_float(fin);

    get_array(fin, rp->w,  3);
    get_array(fin, rp->h,  3);
    get_array(fin, rp->rx, 3);
    get_array(fin, rp->ry, 3);
    get_array(fin, rp->rz, 3);
    get_array(fin, rp->p,  3);

    if (sol_version >= SOL_VERSION_2024_04)
    {
        rp->p0 = get_index(fin);
        rp->p1 = get_index(fin);

        if (rp->p1 < 0)
            rp->p1 = rp->p0;
    }
    else
    {
        rp->p0 = -1;
        rp->p1 = -1;
    }
}

static void sol_load_jump(fs_file fin, struct b_jump *jp)
{
    get_array(fin, jp->p, 3);
    get_array(fin, jp->q, 3);

    jp->r = get_float(fin);

    if (sol_version >= SOL_VERSION_2024_04)
    {
        jp->p0 = get_index(fin);
        jp->p1 = get_index(fin);

        if (jp->p1 < 0)
            jp->p1 = jp->p0;
    }
    else
    {
        jp->p0 = -1;
        jp->p1 = -1;
    }
}

static void sol_load_ball(fs_file fin, struct b_ball *up)
{
    get_array(fin, up->p, 3);

    up->r = get_float(fin);
}

static void sol_load_view(fs_file fin, struct b_view *wp)
{
    get_array(fin, wp->p, 3);
    get_array(fin, wp->q, 3);
}

static void sol_load_dict(fs_file fin, struct b_dict *dp)
{
    dp->ai = get_index(fin);
    dp->aj = get_index(fin);
}

static void sol_load_indx(fs_file fin, struct s_base *fp)
{
    fp->ac = get_index(fin);
    fp->dc = get_index(fin);
    fp->mc = get_index(fin);
    fp->vc = get_index(fin);
    fp->ec = get_index(fin);
    fp->sc = get_index(fin);
    fp->tc = get_index(fin);

    if (sol_version >= SOL_VERSION_1_6)
        fp->oc = get_index(fin);

    fp->gc = get_index(fin);
    fp->lc = get_index(fin);
    fp->nc = get_index(fin);
    fp->pc = get_index(fin);
    fp->bc = get_index(fin);
    fp->hc = get_index(fin);
    fp->zc = get_index(fin);
    fp->jc = get_index(fin);
    fp->xc = get_index(fin);
    fp->rc = get_index(fin);
    fp->uc = get_index(fin);
    fp->wc = get_index(fin);
    fp->ic = get_index(fin);
}

/*---------------------------------------------------------------------------*/

/*
 * Append one zero-initialized billboard to fp->rv, growing capacity *cap as
 * needed. Returns the new entry or NULL on allocation failure.
 */
static struct b_bill *sol_add_bill(struct s_base *fp, int *cap)
{
    if (fp->rc >= *cap)
    {
        int n = (*cap > 0) ? (*cap * 2) : 64;
        struct b_bill *rv;

        while (n <= fp->rc)
            n *= 2;

        if (!(rv = (struct b_bill *) realloc(fp->rv, n * sizeof (*fp->rv))))
            return NULL;

        fp->rv = rv;
        *cap   = n;
    }

    memset(fp->rv + fp->rc, 0, sizeof (*fp->rv));
    return fp->rv + fp->rc++;
}

/*
 * Convert geoms matching material mi in fp->iv[g0 .. g0 + gc) into
 * particle billboards, deduplicating vertices via seen/stamp.
 */
static int sol_part_geoms(struct s_base *fp, int *cap,
                          const struct b_body *bp,
                          int g0, int gc, int mi,
                          int *seen, int stamp)
{
    int gi, c;

    for (gi = 0; gi < gc; gi++)
    {
        const struct b_geom *gp = fp->gv + fp->iv[g0 + gi];
        const int ov[3] = { gp->oi, gp->oj, gp->ok };

        if (gp->mi != mi)
            continue;

        for (c = 0; c < 3; c++)
        {
            const struct b_offs *op = fp->ov + ov[c];
            struct b_bill *rp;

            /* Skip vertices already added for this (material, body) pair. */

            if (seen[op->vi] == stamp)
                continue;

            seen[op->vi] = stamp;

            if (!(rp = sol_add_bill(fp, cap)))
                return 0;

            /* Populate particle billboard from vertex and body paths. */

            rp->mi   = mi;
            rp->w[0] = 0.16f;
            rp->h[0] = 0.16f;

            v_cpy(rp->p, fp->vv[op->vi].p);

            rp->p0 = bp->p0;
            rp->p1 = bp->p1;
        }
    }

    return 1;
}

/*
 * Convert M_PARTICLE mesh vertices into in-memory particle billboards,
 * grouped contiguously by material. Runs before sol_load_vary so path
 * movers are created for the generated billboards.
 */
static int sol_part_bill(struct s_base *fp)
{
    int *seen;
    int bi, li, mi;
    int has_part = 0, cap = fp->rc, stamp = 0;

    /* Bail out early if the solid has no particle materials. */

    for (mi = 0; mi < fp->mc; mi++)
        if (fp->mv[mi].fl & M_PARTICLE)
        {
            has_part = 1;
            break;
        }

    if (!has_part || fp->gc <= 0 || fp->bc <= 0 || fp->vc <= 0)
        return 1;

    if (!(seen = (int *) calloc(fp->vc, sizeof (int))))
        return 0;

    /* Convert lump and body particle geoms grouped by material. */

    for (mi = 0; mi < fp->mc; mi++)
        if (fp->mv[mi].fl & M_PARTICLE)
            for (bi = 0; bi < fp->bc; bi++)
            {
                const struct b_body *bp = fp->bv + bi;

                stamp++;

                for (li = 0; li < bp->lc; li++)
                    if (!sol_part_geoms(fp, &cap, bp,
                                        fp->lv[bp->l0 + li].g0,
                                        fp->lv[bp->l0 + li].gc,
                                        mi, seen, stamp))
                        goto fail;

                if (!sol_part_geoms(fp, &cap, bp, bp->g0, bp->gc,
                                    mi, seen, stamp))
                    goto fail;
            }

    free(seen);
    return 1;

fail:
    free(seen);
    return 0;
}

static int sol_load_file(fs_file fin, struct s_base *fp)
{
    int i;

    if (!sol_file(fin))
        return 0;

    sol_load_indx(fin, fp);

    if (fp->ac && !(fp->av = (char *)          calloc(fp->ac, sizeof (*fp->av)))) goto fail;
    if (fp->mc && !(fp->mv = (struct b_mtrl *) calloc(fp->mc, sizeof (*fp->mv)))) goto fail;
    if (fp->vc && !(fp->vv = (struct b_vert *) calloc(fp->vc, sizeof (*fp->vv)))) goto fail;
    if (fp->ec && !(fp->ev = (struct b_edge *) calloc(fp->ec, sizeof (*fp->ev)))) goto fail;
    if (fp->sc && !(fp->sv = (struct b_side *) calloc(fp->sc, sizeof (*fp->sv)))) goto fail;
    if (fp->tc && !(fp->tv = (struct b_texc *) calloc(fp->tc, sizeof (*fp->tv)))) goto fail;
    if (fp->oc && !(fp->ov = (struct b_offs *) calloc(fp->oc, sizeof (*fp->ov)))) goto fail;
    if (fp->gc && !(fp->gv = (struct b_geom *) calloc(fp->gc, sizeof (*fp->gv)))) goto fail;
    if (fp->lc && !(fp->lv = (struct b_lump *) calloc(fp->lc, sizeof (*fp->lv)))) goto fail;
    if (fp->nc && !(fp->nv = (struct b_node *) calloc(fp->nc, sizeof (*fp->nv)))) goto fail;
    if (fp->pc && !(fp->pv = (struct b_path *) calloc(fp->pc, sizeof (*fp->pv)))) goto fail;
    if (fp->bc && !(fp->bv = (struct b_body *) calloc(fp->bc, sizeof (*fp->bv)))) goto fail;
    if (fp->hc && !(fp->hv = (struct b_item *) calloc(fp->hc, sizeof (*fp->hv)))) goto fail;
    if (fp->zc && !(fp->zv = (struct b_goal *) calloc(fp->zc, sizeof (*fp->zv)))) goto fail;
    if (fp->jc && !(fp->jv = (struct b_jump *) calloc(fp->jc, sizeof (*fp->jv)))) goto fail;
    if (fp->xc && !(fp->xv = (struct b_swch *) calloc(fp->xc, sizeof (*fp->xv)))) goto fail;
    if (fp->rc && !(fp->rv = (struct b_bill *) calloc(fp->rc, sizeof (*fp->rv)))) goto fail;
    if (fp->uc && !(fp->uv = (struct b_ball *) calloc(fp->uc, sizeof (*fp->uv)))) goto fail;
    if (fp->wc && !(fp->wv = (struct b_view *) calloc(fp->wc, sizeof (*fp->wv)))) goto fail;
    if (fp->dc && !(fp->dv = (struct b_dict *) calloc(fp->dc, sizeof (*fp->dv)))) goto fail;
    if (fp->ic && !(fp->iv = (int *)           calloc(fp->ic, sizeof (*fp->iv)))) goto fail;

    if (fp->ac)
        fs_read(fp->av, fp->ac, fin);

    for (i = 0; i < fp->dc; i++) sol_load_dict(fin, fp->dv + i);
    for (i = 0; i < fp->mc; i++) sol_load_mtrl(fin, fp->mv + i);
    for (i = 0; i < fp->vc; i++) sol_load_vert(fin, fp->vv + i);
    for (i = 0; i < fp->ec; i++) sol_load_edge(fin, fp->ev + i);
    for (i = 0; i < fp->sc; i++) sol_load_side(fin, fp->sv + i);
    for (i = 0; i < fp->tc; i++) sol_load_texc(fin, fp->tv + i);
    for (i = 0; i < fp->oc; i++) sol_load_offs(fin, fp->ov + i);
    for (i = 0; i < fp->gc; i++) sol_load_geom(fin, fp->gv + i, fp);
    for (i = 0; i < fp->lc; i++) sol_load_lump(fin, fp->lv + i);
    for (i = 0; i < fp->nc; i++) sol_load_node(fin, fp->nv + i);
    for (i = 0; i < fp->pc; i++) sol_load_path(fin, fp->pv + i);
    for (i = 0; i < fp->bc; i++) sol_load_body(fin, fp->bv + i);
    for (i = 0; i < fp->hc; i++) sol_load_item(fin, fp->hv + i);
    for (i = 0; i < fp->zc; i++) sol_load_goal(fin, fp->zv + i);
    for (i = 0; i < fp->jc; i++) sol_load_jump(fin, fp->jv + i);
    for (i = 0; i < fp->xc; i++) sol_load_swch(fin, fp->xv + i);
    for (i = 0; i < fp->rc; i++) sol_load_bill(fin, fp->rv + i);
    for (i = 0; i < fp->uc; i++) sol_load_ball(fin, fp->uv + i);
    for (i = 0; i < fp->wc; i++) sol_load_view(fin, fp->wv + i);
    for (i = 0; i < fp->ic; i++) fp->iv[i] = get_index(fin);

    /* Magically "fix" all of our code. */

    if (!fp->uc)
    {
        fp->uc = 1;
        if (!(fp->uv = (struct b_ball *) calloc(fp->uc, sizeof (*fp->uv))))
            goto fail;
    }

    /* Add lit flag to old materials. */

    if (sol_version <= SOL_VERSION_1_6)
    {
        for (i = 0; i < fp->mc; ++i)
            fp->mv[i].fl |= M_LIT;

        for (i = 0; i < fp->rc; ++i)
          fp->mv[fp->rv[i].mi].fl &= ~M_LIT;
    }

    /* Upgrade legacy lit particle materials to unlit sparkle materials. */

    for (i = 0; i < fp->mc; ++i)
        if ((fp->mv[i].fl & (M_PARTICLE | M_LIT)) == (M_PARTICLE | M_LIT))
        {
            fp->mv[i].fl &= ~M_LIT;
            fp->mv[i].fl |=  M_SPARKLE;
        }

    /* Convert M_PARTICLE meshes to particle billboards. */

    if (!sol_part_bill(fp))
        goto fail;

    return 1;

fail:
    sol_free_base(fp);
    return 0;
}

static int sol_load_head(fs_file fin, struct s_base *fp)
{
    if (!sol_file(fin))
        return 0;

    sol_load_indx(fin, fp);

    if (fp->ac)
    {
        if (!(fp->av = (char *) calloc(fp->ac, sizeof (*fp->av))))
            goto fail;
        fs_read(fp->av, fp->ac, fin);
    }

    if (fp->dc)
    {
        int i;

        if (!(fp->dv = (struct b_dict *) calloc(fp->dc, sizeof (*fp->dv))))
            goto fail;

        for (i = 0; i < fp->dc; i++)
            sol_load_dict(fin, fp->dv + i);
    }

    return 1;

fail:
    sol_free_base(fp);
    return 0;
}

int sol_load_base(struct s_base *fp, const char *filename)
{
    fs_file fin;
    int res = 0;

    if (!fp || !filename)
        return 0;

    memset(fp, 0, sizeof (*fp));

    if ((fin = fs_open_read(filename)))
    {
        res = sol_load_file(fin, fp);
        fs_close(fin);
    }
    return res;
}

int sol_load_meta(struct s_base *fp, const char *filename)
{
    fs_file fin;
    int res = 0;

    if (!fp || !filename)
        return 0;

    memset(fp, 0, sizeof (*fp));

    if ((fin = fs_open_read(filename)))
    {
        res = sol_load_head(fin, fp);
        fs_close(fin);
    }
    return res;
}

void sol_free_base(struct s_base *fp)
{
    if (!fp)
        return;

    if (fp->av) free(fp->av);
    if (fp->mv) free(fp->mv);
    if (fp->vv) free(fp->vv);
    if (fp->ev) free(fp->ev);
    if (fp->sv) free(fp->sv);
    if (fp->tv) free(fp->tv);
    if (fp->ov) free(fp->ov);
    if (fp->gv) free(fp->gv);
    if (fp->lv) free(fp->lv);
    if (fp->nv) free(fp->nv);
    if (fp->pv) free(fp->pv);
    if (fp->bv) free(fp->bv);
    if (fp->hv) free(fp->hv);
    if (fp->zv) free(fp->zv);
    if (fp->jv) free(fp->jv);
    if (fp->xv) free(fp->xv);
    if (fp->rv) free(fp->rv);
    if (fp->uv) free(fp->uv);
    if (fp->wv) free(fp->wv);
    if (fp->dv) free(fp->dv);
    if (fp->iv) free(fp->iv);

    memset(fp, 0, sizeof (*fp));
}

/*---------------------------------------------------------------------------*/

static void sol_stor_mtrl(fs_file fout, struct b_mtrl *mp)
{
    put_array(fout, mp->d, 4);
    put_array(fout, mp->a, 4);
    put_array(fout, mp->s, 4);
    put_array(fout, mp->e, 4);
    put_array(fout, mp->h, 1);
    put_index(fout, mp->fl);

    fs_write(mp->f, PATHMAX, fout);

    if (mp->fl & M_ALPHA_TEST)
    {
        put_index(fout, mp->alpha_func);
        put_float(fout, mp->alpha_ref);
    }
}

static void sol_stor_vert(fs_file fout, struct b_vert *vp)
{
    put_array(fout,  vp->p, 3);
}

static void sol_stor_edge(fs_file fout, struct b_edge *ep)
{
    put_index(fout, ep->vi);
    put_index(fout, ep->vj);
}

static void sol_stor_side(fs_file fout, struct b_side *sp)
{
    put_array(fout, sp->n, 3);
    put_float(fout, sp->d);
}

static void sol_stor_texc(fs_file fout, struct b_texc *tp)
{
    put_array(fout,  tp->u, 2);
}

static void sol_stor_offs(fs_file fout, struct b_offs *op)
{
    put_index(fout, op->ti);
    put_index(fout, op->si);
    put_index(fout, op->vi);
}

static void sol_stor_geom(fs_file fout, struct b_geom *gp)
{
    put_index(fout, gp->mi);
    put_index(fout, gp->oi);
    put_index(fout, gp->oj);
    put_index(fout, gp->ok);
}

static void sol_stor_lump(fs_file fout, struct b_lump *lp)
{
    put_index(fout, lp->fl);
    put_index(fout, lp->v0);
    put_index(fout, lp->vc);
    put_index(fout, lp->e0);
    put_index(fout, lp->ec);
    put_index(fout, lp->g0);
    put_index(fout, lp->gc);
    put_index(fout, lp->s0);
    put_index(fout, lp->sc);
}

static void sol_stor_node(fs_file fout, struct b_node *np)
{
    put_index(fout, np->si);
    put_index(fout, np->ni);
    put_index(fout, np->nj);
    put_index(fout, np->l0);
    put_index(fout, np->lc);
}

static void sol_stor_path(fs_file fout, struct b_path *pp)
{
    put_array(fout, pp->p, 3);
    put_float(fout, pp->t);
    put_index(fout, pp->pi);
    put_index(fout, pp->f);
    put_index(fout, pp->s);
    put_index(fout, pp->fl);

    if (pp->fl & P_ORIENTED)
        put_array(fout, pp->e, 4);

    if (pp->fl & P_PARENTED)
    {
        put_index(fout, pp->p0);
        put_index(fout, pp->p1);
    }
}

static void sol_stor_body(fs_file fout, struct b_body *bp)
{
    put_index(fout, bp->p0);
    put_index(fout, bp->p1);
    put_index(fout, bp->ni);
    put_index(fout, bp->l0);
    put_index(fout, bp->lc);
    put_index(fout, bp->g0);
    put_index(fout, bp->gc);
}

static void sol_stor_item(fs_file fout, struct b_item *hp)
{
    put_array(fout, hp->p, 3);
    put_index(fout, hp->t);
    put_index(fout, hp->n);
    put_index(fout, hp->p0);
    put_index(fout, hp->p1);
}

static void sol_stor_goal(fs_file fout, struct b_goal *zp)
{
    put_array(fout, zp->p, 3);
    put_float(fout, zp->r);
    put_index(fout, zp->p0);
    put_index(fout, zp->p1);
}

static void sol_stor_swch(fs_file fout, struct b_swch *xp)
{
    put_array(fout, xp->p, 3);
    put_float(fout, xp->r);
    put_index(fout, xp->pi);
    put_float(fout, xp->t);
    put_float(fout, xp->t);
    put_index(fout, xp->f);
    put_index(fout, xp->f);
    put_index(fout, xp->i);
    put_index(fout, xp->p0);
    put_index(fout, xp->p1);
}

static void sol_stor_bill(fs_file fout, struct b_bill *rp)
{
    put_index(fout, rp->fl);
    put_index(fout, rp->mi);
    put_float(fout, rp->t);
    put_float(fout, rp->d);
    put_array(fout, rp->w,  3);
    put_array(fout, rp->h,  3);
    put_array(fout, rp->rx, 3);
    put_array(fout, rp->ry, 3);
    put_array(fout, rp->rz, 3);
    put_array(fout, rp->p,  3);
    put_index(fout, rp->p0);
    put_index(fout, rp->p1);
}

static void sol_stor_jump(fs_file fout, struct b_jump *jp)
{
    put_array(fout, jp->p, 3);
    put_array(fout, jp->q, 3);
    put_float(fout, jp->r);
    put_index(fout, jp->p0);
    put_index(fout, jp->p1);
}

static void sol_stor_ball(fs_file fout, struct b_ball *bp)
{
    put_array(fout, bp->p, 3);
    put_float(fout, bp->r);
}

static void sol_stor_view(fs_file fout, struct b_view *wp)
{
    put_array(fout,  wp->p, 3);
    put_array(fout,  wp->q, 3);
}

static void sol_stor_dict(fs_file fout, struct b_dict *dp)
{
    put_index(fout, dp->ai);
    put_index(fout, dp->aj);
}

static void sol_stor_file(fs_file fout, struct s_base *fp)
{
    int i;
    int magic   = SOL_MAGIC;
    int version = SOL_VERSION_CURR;

    put_index(fout, magic);
    put_index(fout, version);

    put_index(fout, fp->ac);
    put_index(fout, fp->dc);
    put_index(fout, fp->mc);
    put_index(fout, fp->vc);
    put_index(fout, fp->ec);
    put_index(fout, fp->sc);
    put_index(fout, fp->tc);
    put_index(fout, fp->oc);
    put_index(fout, fp->gc);
    put_index(fout, fp->lc);
    put_index(fout, fp->nc);
    put_index(fout, fp->pc);
    put_index(fout, fp->bc);
    put_index(fout, fp->hc);
    put_index(fout, fp->zc);
    put_index(fout, fp->jc);
    put_index(fout, fp->xc);
    put_index(fout, fp->rc);
    put_index(fout, fp->uc);
    put_index(fout, fp->wc);
    put_index(fout, fp->ic);

    fs_write(fp->av, fp->ac, fout);

    for (i = 0; i < fp->dc; i++) sol_stor_dict(fout, fp->dv + i);
    for (i = 0; i < fp->mc; i++) sol_stor_mtrl(fout, fp->mv + i);
    for (i = 0; i < fp->vc; i++) sol_stor_vert(fout, fp->vv + i);
    for (i = 0; i < fp->ec; i++) sol_stor_edge(fout, fp->ev + i);
    for (i = 0; i < fp->sc; i++) sol_stor_side(fout, fp->sv + i);
    for (i = 0; i < fp->tc; i++) sol_stor_texc(fout, fp->tv + i);
    for (i = 0; i < fp->oc; i++) sol_stor_offs(fout, fp->ov + i);
    for (i = 0; i < fp->gc; i++) sol_stor_geom(fout, fp->gv + i);
    for (i = 0; i < fp->lc; i++) sol_stor_lump(fout, fp->lv + i);
    for (i = 0; i < fp->nc; i++) sol_stor_node(fout, fp->nv + i);
    for (i = 0; i < fp->pc; i++) sol_stor_path(fout, fp->pv + i);
    for (i = 0; i < fp->bc; i++) sol_stor_body(fout, fp->bv + i);
    for (i = 0; i < fp->hc; i++) sol_stor_item(fout, fp->hv + i);
    for (i = 0; i < fp->zc; i++) sol_stor_goal(fout, fp->zv + i);
    for (i = 0; i < fp->jc; i++) sol_stor_jump(fout, fp->jv + i);
    for (i = 0; i < fp->xc; i++) sol_stor_swch(fout, fp->xv + i);
    for (i = 0; i < fp->rc; i++) sol_stor_bill(fout, fp->rv + i);
    for (i = 0; i < fp->uc; i++) sol_stor_ball(fout, fp->uv + i);
    for (i = 0; i < fp->wc; i++) sol_stor_view(fout, fp->wv + i);
    for (i = 0; i < fp->ic; i++) put_index(fout, fp->iv[i]);
}

int sol_stor_base(struct s_base *fp, const char *filename)
{
    fs_file fout;

    if ((fout = fs_open_write(filename)))
    {
        sol_stor_file(fout, fp);
        fs_close(fout);

        return 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/

const struct path tex_paths[4] = {
    { "textures/", ".png" },
    { "textures/", ".jpg" },
    { "",          ".png" },
    { "",          ".jpg" }
};

const struct path mtrl_paths[2] = {
    { "textures/", "" },
    { "",          "" }
};

/*---------------------------------------------------------------------------*/

/*
 * This has to match up with mtrl_func_syms in mtrl.c.
 */
static const char mtrl_func_names[8][16] = {
    "always",
    "equal",
    "gequal",
    "greater",
    "lequal",
    "less",
    "never",
    "notequal"
};

static const struct
{
    char name[16];
    int flag;
} mtrl_flags[] = {
    { "additive",       M_ADDITIVE },
    { "clamp-s",        M_CLAMP_S },
    { "clamp-t",        M_CLAMP_T },
    { "decal",          M_DECAL },
    { "environment",    M_ENVIRONMENT },
    { "reflective",     M_REFLECTIVE },
    { "shadowed",       M_SHADOWED },
    { "transparent",    M_TRANSPARENT },
    { "two-sided",      M_TWO_SIDED },
    { "particle",       M_PARTICLE },
    { "lit",            M_LIT },
    { "filter-nearest", M_FILTER_NEAREST },
    { "sparkle",        M_SPARKLE },
};

int mtrl_read(struct b_mtrl *mp, const char *name)
{
    static char line[MAXSTR];
    static char word[MAXSTR];

    fs_file fp;
    int i;

    if (mp && name && *name)
    {
        SAFECPY(mp->f, name);

        mp->a[0] = mp->a[1] = mp->a[2] = 0.2f;
        mp->d[0] = mp->d[1] = mp->d[2] = 0.8f;
        mp->s[0] = mp->s[1] = mp->s[2] = 0.0f;
        mp->e[0] = mp->e[1] = mp->e[2] = 0.0f;
        mp->a[3] = mp->d[3] = mp->s[3] = mp->e[3] = 1.0f;
        mp->h[0] = 0.0f;
        mp->fl   = 0;
        mp->angle = 45.0f;

        mp->alpha_func = 0;
        mp->alpha_ref  = 0.0f;

        fp = NULL;

        for (i = 0; i < ARRAYSIZE(mtrl_paths); i++)
        {
            CONCAT_PATH(line, &mtrl_paths[i], name);

            if ((fp = fs_open_read(line)))
                break;
        }

        if (fp)
        {
            char str[16] = "";

            while (fs_gets(line, sizeof (line), fp))
            {
                char *p = strip_newline(line);

                if (sscanf(p, "diffuse %f %f %f %f",
                           &mp->d[0], &mp->d[1],
                           &mp->d[2], &mp->d[3]) == 4)
                {
                }
                else if (sscanf(p, "ambient %f %f %f %f",
                                &mp->a[0], &mp->a[1],
                                &mp->a[2], &mp->a[3]) == 4)
                {
                }
                else if (sscanf(p, "specular %f %f %f %f",
                                &mp->s[0], &mp->s[1],
                                &mp->s[2], &mp->s[3]) == 4)
                {
                }
                else if (sscanf(p, "emissive %f %f %f %f",
                                &mp->e[0], &mp->e[1],
                                &mp->e[2], &mp->e[3]) == 4)
                {
                }
                else if (sscanf(p, "shininess %f", &mp->h[0]) == 1)
                {
                }
                else if (strncmp(p, "flags ", 6) == 0)
                {
                    int f = 0;
                    int n;

                    p += 6;

                    while (sscanf(p, "%s%n", word, &n) > 0)
                    {
                        for (i = 0; i < ARRAYSIZE(mtrl_flags); i++)
                            if (strcmp(word, mtrl_flags[i].name) == 0)
                            {
                                f |= mtrl_flags[i].flag;
                                break;
                            }

                        p += n;
                    }

                    mp->fl = f;
                }
                else if (sscanf(p, "angle %f", &mp->angle) == 1)
                {
                }
                else if (sscanf(p, "alpha-test %15s %f",
                                str, &mp->alpha_ref) == 2)
                {
                    mp->fl |= M_ALPHA_TEST;

                    for (i = 0; i < ARRAYSIZE(mtrl_func_names); i++)
                        if (strcmp(str, mtrl_func_names[i]) == 0)
                        {
                            mp->alpha_func = i;
                            break;
                        }
                }
                else /* Unknown directive */;
            }

            /* Clamp particle textures and upgrade legacy lit particles to sparkle. */

            if (mp->fl & M_PARTICLE)
            {
                mp->fl |= M_CLAMP_S | M_CLAMP_T;

                if (mp->fl & M_LIT)
                {
                    mp->fl &= ~M_LIT;
                    mp->fl |=  M_SPARKLE;
                }
            }

            fs_close(fp);
            return 1;
        }
        else /* Unknown material */;
    }
    return 0;
}

/*---------------------------------------------------------------------------*/
