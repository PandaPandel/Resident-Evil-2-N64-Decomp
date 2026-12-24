#include "common.h"
#include "game.h"
#include "draw.h"
#include "gmath.h"
#include "main.h"
#include "sched.h"
#include "tm_rt.h"

s32 gProjectionUnused[4] = { 0 }; /* read by nothing */

s32 gMtxScaleShift = 2;

f32 gPerspScale = 1.0f;

f32 gPerspAspectWidth = 545.0f;

f32 gPerspHalfHeight = 113.0f;

u16 gProjDistX = 1;

u16 gProjDistY = 1;

f32 gProjDepthScale = 1.0f;

f32 gProjDepthOffset = 1.0f;

// Sets the projection distance and the perspective derived from it.
void SetGeomScreen(s32 proj_dist) {
    Camera *cam = &gCamera;
    s32 dist;
    f64 d;

    dist = proj_dist << 7;
    cam->proj_dist = dist;
    gProjDistX = proj_dist;
    d = dist;
    gProjDepthScale = (d + 512.0) / (512.0 - d);
    gProjDistY = (proj_dist * 0xF0) / 224;
    gProjDepthOffset = (d * 1024.0) / (512.0 - d);
    cam->fovy = math_atan2_asin_table(gPerspHalfHeight / (f32) proj_dist, 1.0f) * 114.59155f;
    cam->far = cam->proj_dist * 0.25f;
    cam->aspect = gPerspAspectWidth / 384.0f;
    cam->near = 128.0f;
    guPerspective(&cam->proj_mtx, &cam->persp_norm, cam->fovy, cam->aspect, 128.0f, cam->far,
                  gPerspScale);
}

void cam_reset_view(void) {
    Camera *p = &gCamera;

    cam_init_viewport();
    guMtxIdent(&p->modelview_mtx);
    p->view_rot0 = 0;
    p->view_rot1 = 0;
    p->view_rot2 = 0;
    p->view_rot3 = 1.0f;
    p->view_trans_x = 0;
    p->view_trans_y = 0;
    p->view_trans_z = -300.0f;
    p->shade_only = 0;
    p->jh_move_count = 0;
    p->zbuffer = 1;
}

void cam_init_viewport(void) {
    s16 x;
    s16 y;

    gCamera.vscale_z = 0x1FF;
    gCamera.vtrans_z = 0x1FF;
    gCamera.vscale_w = 0;
    gCamera.vtrans_w = 0;
    x = gScreenWidth << 1;
    y = gScreenHeight << 1;
    gCamera.vscale_x = x;
    gCamera.vscale_y = y;
    gCamera.vtrans_x = x;
    gCamera.vtrans_y = y;
}

void cam_draw_render_queue(void) {
    draw_queued_nodes();
}

/* Writes the camera to a display list: the viewport, the projection (guPerspective into proj_mtx), the
   modelview and view matrices, and the shading state, z-buffered or not by zbuffer. With no list given
   it writes to G.task1_gdl and then calls draw_queue_reset. */
Gfx *cam_write_view_dl(Gfx *gdl) {
    Camera *cam = &gCamera;
    Gfx *list = NULL;

    if (gdl == NULL) {
        gdl = G.task1_gdl;
        list = gdl;
    }
    gDPPipeSync(gdl++);
    gSPViewport(gdl++, &cam->vscale_x);
    guPerspective(&cam->proj_mtx, &cam->persp_norm, cam->fovy, cam->aspect, cam->near, cam->far,
                  gPerspScale);
    gSPMatrix(gdl++, &cam->proj_mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(gdl++, cam->persp_norm);
    gSPMatrix(gdl++, &cam->modelview_mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetCombineMode(gdl++, G_CC_SHADE, G_CC_SHADE);
    gSPMatrix(gdl++, &cam->view_mtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
    gSPTexture(gdl++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
    gDPSetTexturePersp(gdl++, G_TP_PERSP);
    gSPClearGeometryMode(gdl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                    G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    if (cam->zbuffer) {
        gSPSetGeometryMode(gdl++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
        gDPSetRenderMode(gdl++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    } else {
        gSPSetGeometryMode(gdl++, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
        gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    }
    gDPSetDepthSource(gdl++, G_ZS_PIXEL);
    gDPSetCycleType(gdl++, G_CYC_1CYCLE);
    if (list) {
        G.task1_gdl = gdl;
        draw_queue_reset();
    }
    return gdl;
}
