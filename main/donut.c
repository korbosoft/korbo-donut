#include <gccore.h>
#include <math.h>
#include <grrlib.h>
#include <stdlib.h>
#include <string.h>

#include "colors.h"
#include "donut.h"
#include "grrproxy.h"
#include "input.h"
#include "strings.h"
#include "tex.h"
#include "text.h"

#define ROW_LUT_ENTRIES 65536
#define CHAR_SIG_STRIDE (4 * 2)

const unsigned char shapeLut[4][ROW_LUT_ENTRIES] = {
	{
		#embed "shapeLut_0.bin"
	},
	{
		#embed "shapeLut_1.bin"
	},
	{
		#embed "shapeLut_2.bin"
	},
	{
		#embed "shapeLut_3.bin"
	},
};

const u8 charSig[128 * CHAR_SIG_STRIDE] = {
	#embed "charSig.bin"
};

static GRRLIB_texImg *donutBuffer;

typedef struct {
	f32 pos0[3];
	f32 nrm0[3];
	f32 tex0[2];
	u32 col;
	f32 pos1[3];
	f32 nrm1[3];
	f32 tex1[2];
} DonutModel;

#include <gctypes.h>
#include <math.h>

static u16 srgb_to_lin[256];
static u8  lin_to_srgb[4096];

void init_luma_lut(void) {
	u8 i = 0;
	do {
		f32 f = i / 255.0f;
		f32 lin = (f <= 0.04045f) ? (f / 12.92f) : powf((f + 0.055f) / 1.055f, 2.4f);
		srgb_to_lin[i] = (u16)(lin * 4095.0f + 0.5f);
	} while (++i != 0);
	for (u16 j = 0; j < 4096; j++) {
		f32 lin = j / 4095.0f;
		f32 srgb = (lin <= 0.0031308f) ? (lin * 12.92f) : (1.055f * powf(lin, 1.0f / 2.4f) - 0.055f);
		lin_to_srgb[j] = (u8)(srgb * 255.0f + 0.5f);
	}
}

static inline u8 rgb_to_luma(u8 r, u8 g, u8 b) {
	return lin_to_srgb[(54 * srgb_to_lin[r] + 183 * srgb_to_lin[g] + 19 * srgb_to_lin[b]) >> 8];
}

static DonutModelOptions donutOptions;
static DonutModel donutModel[DONUT_RINGS][DONUT_SIDES + 1];

static void draw_donut(DonutModelOptions newDonutOptions, bool filled) {
	if ((donutOptions.major != newDonutOptions.major) ||
		(donutOptions.minor != newDonutOptions.minor) ||
		(donutOptions.col != newDonutOptions.col)) {
		const f32 ringDelta = 2.0 * M_PI / DONUT_RINGS;
	const f32 sideDelta = 2.0 * M_PI / DONUT_SIDES;

	f32 theta = 0.0f;
	f32 cosTheta = 1.0f;
	f32 sinTheta = 0.0f;

	donutOptions.major = newDonutOptions.major;
	donutOptions.minor = newDonutOptions.minor;
	donutOptions.col = newDonutOptions.col;
	for (int i = 0; i < DONUT_RINGS; i++) {
		const f32 theta1 = theta + ringDelta;
		const f32 cosTheta1 = cosf(theta1);
		const f32 sinTheta1 = sinf(theta1);

		const f32 u0 = (f32)i / DONUT_RINGS;
		const f32 u1 = (f32)(i + 1) / DONUT_RINGS;
		GX_Begin(filled ? GX_TRIANGLESTRIP : GX_LINESTRIP, GX_VTXFMT0, 2*(DONUT_SIDES + 1));
		f32 phi = M_PI;
		for (int j = 0; j <= DONUT_SIDES; j++) {
			const f32 cosPhi = cosf(phi), sinPhi = sinf(phi);
			const f32 dist = donutOptions.major + donutOptions.minor*cosPhi;

			const f32 v = (f32)j / DONUT_SIDES;
			const f32 z = donutOptions.minor*sinPhi;

			GX_Position3f32(cosTheta1*dist, -sinTheta1*dist, z);
			donutModel[i][j].pos1[0] = cosTheta1*dist;
			donutModel[i][j].pos1[1] = -sinTheta1*dist;
			donutModel[i][j].pos1[2] = z;
			GX_Normal3f32(cosTheta1*cosPhi, -sinTheta1*cosPhi, sinPhi);
			donutModel[i][j].nrm1[0] = cosTheta1*cosPhi;
			donutModel[i][j].nrm1[1] = -sinTheta1*cosPhi;
			donutModel[i][j].nrm1[2] = sinPhi;
			GX_Color1u32(donutOptions.col);
			GX_TexCoord2f32(u1, v);
			donutModel[i][j].tex1[0] = u1;
			donutModel[i][j].tex1[1] = v;

			GX_Position3f32(cosTheta*dist, -sinTheta*dist, z);
			donutModel[i][j].pos0[0] = cosTheta*dist;
			donutModel[i][j].pos0[1] = -sinTheta*dist;
			donutModel[i][j].pos0[2] = z;
			GX_Normal3f32(cosTheta*cosPhi, -sinTheta*cosPhi, sinPhi);
			donutModel[i][j].nrm0[0] = cosTheta*cosPhi;
			donutModel[i][j].nrm0[1] = -sinTheta*cosPhi;
			donutModel[i][j].nrm0[2] = sinPhi;
			GX_Color1u32(donutOptions.col);
			GX_TexCoord2f32(u0, v);
			donutModel[i][j].tex0[0] = u0;
			donutModel[i][j].tex0[1] = v;
			phi += sideDelta;
		}
		GX_End();

		cosTheta = cosTheta1;
		sinTheta = sinTheta1;
		theta = theta1;
	}
		} else {
			for (int i = 0; i < DONUT_RINGS; i++) {
				GX_Begin(filled ? GX_TRIANGLESTRIP : GX_LINESTRIP, GX_VTXFMT0, 2*(DONUT_SIDES + 1));
				for (int j = 0; j <= DONUT_SIDES; j++) {
					GX_Position3f32(donutModel[i][j].pos1[0],
									donutModel[i][j].pos1[1],
					 donutModel[i][j].pos1[2]);
					GX_Normal3f32(donutModel[i][j].nrm1[0],
								  donutModel[i][j].nrm1[1],
				   donutModel[i][j].nrm1[2]);
					GX_Color1u32(donutOptions.col);
					GX_TexCoord2f32(donutModel[i][j].tex1[0],
									donutModel[i][j].tex1[1]);

					GX_Position3f32(donutModel[i][j].pos0[0],
									donutModel[i][j].pos0[1],
					 donutModel[i][j].pos0[2]);
					GX_Normal3f32(donutModel[i][j].nrm0[0],
								  donutModel[i][j].nrm0[1],
				   donutModel[i][j].nrm0[2]);
					GX_Color1u32(donutOptions.col);
					GX_TexCoord2f32(donutModel[i][j].tex0[0],
									donutModel[i][j].tex0[1]);
				}
				GX_End();
			}
		}
}

void donut_init(void) {
	donutBuffer = GRRLIB_CreateEmptyTexture(DONUT_WIDTH*2 + DONUT_WIDTH*2 % 4, DONUT_HEIGHT*4);
	init_luma_lut();
	tex_init();
}

void donut_free(void) {
	GRRLIB_FreeTexture(donutBuffer);
	tex_free();
}

void render_frame(f32 A, f32 B, Donut flavor, bool renderingType, bool manual, bool doSprinkles) {
	static Mtx base_orientation = {
		{1.0f, 0.0f, 0.0f, 0.0f},
		{0.0f, 1.0f, 0.0f, 0.0f},
		{0.0f, 0.0f, 1.0f, 0.0f}
	};
	static f32 z_rad = 0.0f;

	static bool last_manual = false;

	Mtx model, rot_z, model2, normal;

	s8 stick_x = PAD_StickX(0);
	s8 stick_y = PAD_StickY(0);

	f32 norm_x = 0.0f;
	f32 norm_y = 0.0f;
	f32 c_magnitude = 0.0f;
	f32 c_direction_x = 0.0f;

	if (stick_x > GC_DEADZONE)       norm_x = (f32)(stick_x - GC_DEADZONE) / (100 - GC_DEADZONE);
	else if (stick_x < -GC_DEADZONE) norm_x = (f32)(stick_x + GC_DEADZONE) / (100 - GC_DEADZONE);

	if (stick_y > GC_DEADZONE)       norm_y = (f32)(stick_y - GC_DEADZONE) / (100 - GC_DEADZONE);
	else if (stick_y < -GC_DEADZONE) norm_y = (f32)(stick_y + GC_DEADZONE) / (100 - GC_DEADZONE);

	if (norm_x > 1.0f) norm_x = 1.0f; else if (norm_x < -1.0f) norm_x = -1.0f;
	if (norm_y > 1.0f) norm_y = 1.0f; else if (norm_y < -1.0f) norm_y = -1.0f;

	#ifdef HW_RVL
	expansion_t exp;
	WPAD_Expansion(0, &exp);

	if (exp.type == WPAD_EXP_CLASSIC) {
		f32 l_mag = exp.classic.ljs.mag;
		f32 l_ang = exp.classic.ljs.ang;

		if (l_mag > DEADZONE) {
			f32 rescaled_l_mag = (l_mag - DEADZONE) / (1.0f - DEADZONE);
			norm_x = rescaled_l_mag * sinf(l_ang * (M_PI / 180.0f));
			norm_y = rescaled_l_mag * cosf(l_ang * (M_PI / 180.0f));
		}

		if (exp.classic.rjs.mag > DEADZONE) {
			c_magnitude = (exp.classic.rjs.mag - DEADZONE) / (1.0f - DEADZONE);
			c_direction_x = sinf(exp.classic.rjs.ang * (M_PI / 180.0f)) * c_magnitude;
		}
	}
	#endif

	if (manual && !last_manual) {
		guMtxIdentity(base_orientation);
		z_rad = 0.0f;
	}
	last_manual = manual;

	if (c_magnitude == 0.0f) {
		s8 c_stick_x = PAD_SubStickX(0);
		s8 c_stick_y = PAD_SubStickY(0);

		f32 fx = (f32)c_stick_x;
		f32 fy = (f32)c_stick_y;
		f32 gc_c_mag = sqrtf((fx * fx) + (fy * fy));

		if (gc_c_mag > (f32)DEADZONE) {
			c_magnitude = (gc_c_mag - (f32)DEADZONE) / (100 - (f32)DEADZONE);
			c_direction_x = (fx / gc_c_mag) * c_magnitude;
		}
	}

	if (c_direction_x)
		z_rad += c_direction_x * (DONUT_ROTATION_SPEED * (M_PI / 180.0f));

	if (manual) {
		Mtx rot_x, rot_y, incremental_rot;

		if (norm_x != 0.0f || norm_y != 0.0f) {
			guMtxRotDeg(rot_x, 'X', norm_y * DONUT_ROTATION_SPEED);
			guMtxRotDeg(rot_y, 'Y', norm_x * DONUT_ROTATION_SPEED);

			guMtxConcat(rot_x, rot_y, incremental_rot);
			guMtxConcat(base_orientation, incremental_rot, base_orientation);
		}

		guMtxCopy(base_orientation, model);
	} else {
		Mtx auto_rot_x, auto_rot_z;
		guMtxRotRad(auto_rot_x, 'X', A);
		guMtxRotRad(auto_rot_z, 'Z', B);

		guMtxConcat(auto_rot_z, auto_rot_x, model);
		z_rad = 0.0f;
	}

	guMtxIdentity(rot_z);
	guMtxRotRad(rot_z, 'Z', z_rad);
	guMtxConcat(model, rot_z, model2);

	guMtxTransApply(model2, model2, 0.0f, 0.0f, -(3.0f / sinf(DegToRad(DONUT_FOV) / 2.0f)));
	guMtxConcat(view, model2, model2);

	GX_LoadPosMtxImm(model2, GX_PNMTX0);

	guMtxCopy(model2, normal);
	normal[0][3] = 0.0f;
	normal[1][3] = 0.0f;
	normal[2][3] = 0.0f;
	GX_LoadNrmMtxImm(normal, GX_PNMTX0);
	GX_SetCurrentMtx(GX_PNMTX0);

	guMtxCopy(normal, normal);
	guMtxScaleApply(normal, normal, 0.5f, -0.5f, 0.0f);
	guMtxTransApply(normal, normal, 0.5f, 0.5f, 1.0f);
	GX_LoadTexMtxImm(normal, GX_TEXMTX0, GX_MTX3x4);

	set_tex(flavor, doSprinkles);

	u32 vertex = RGBA(flavor.vertex.r, flavor.vertex.g, flavor.vertex.b, flavor.vertex.a);

	GX_SetChanCtrl(GX_COLOR0A0, renderingType ? GX_DISABLE : GX_ENABLE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);

	GX_SetViewport(0,0, DONUT_WIDTH*2, DONUT_HEIGHT*4, 0, 1);
	GX_SetScissor(0,0, DONUT_WIDTH*2, DONUT_HEIGHT*4);

	draw_donut((DonutModelOptions){DONUT_MINOR, DONUT_MAJOR, vertex}, true);

	GRRLIB_Screen2Texture(0, 0, donutBuffer, true);

	char frameBuffer[DONUT_WIDTH*DONUT_HEIGHT*20 + 1];
	char *ptr = frameBuffer;
	s16 last_r = -1, last_g = -1, last_b = -1;
	const char ramp[] = " :+(}]fxn3hbX$RQ"; // generated with tools/lutgen.py
	print("\x1b[2H");
	bool nonSpaceCharsPrinted = false;
	for(u8 j = 0; j < DONUT_HEIGHT; j++) {
		for(u8 i = 0; i < DONUT_WIDTH; i++) {
			u16 rowKey[4] = {0, 0, 0, 0};
			u8 block_l[4][2] = {{0}};
			u16 l_avg = 0, r_avg = 0, g_avg = 0, b_avg = 0;
			u32 col;
			u8 r, g, b, l;

			for(u8 py = 0; py < 4; py++) {
				for(u8 px = 0; px < 2; px++) {
					u8 img_x = (i*2) + px;
					u8 img_y = (j*4) + py;

					col = GRRLIB_GetPixelFromtexImg(img_x, img_y, donutBuffer);

					r = R(col);
					g = G(col);
					b = B(col);
					l = rgb_to_luma(r, g, b);

					block_l[py][px] = l;

					r_avg += r;
					g_avg += g;
					b_avg += b;
					l_avg += l;
				}
				rowKey[py] = ((u16)block_l[py][0] << 8) | (u16)block_l[py][1];
			}
			// average
			l_avg >>= 7;
			r_avg >>= 3;
			g_avg >>= 3;
			b_avg >>= 3;

			if (r_avg | g_avg | b_avg) {
				if ((last_r != r_avg) || (last_g != g_avg) || (last_b != b_avg)) {
					ptr = stpcpy(ptr, "\x1b[38;2;");
					ptr = u82Str(ptr, r_avg);
					*ptr++ = ';';
					ptr = u82Str(ptr, g_avg);
					*ptr++ = ';';
					ptr = u82Str(ptr, b_avg);
					*ptr++ = 'm';
					last_r = r_avg;
					last_g = g_avg;
					last_b = b_avg;
				}
				if (renderingType) {
					*ptr++ = ramp[l_avg];
				} else {
					u8 candidates[4];
					for (u8 py = 0; py < 4; py++) {
						candidates[py] = shapeLut[py][rowKey[py]];
					}

					u8 best_char = candidates[0];
					u32 min_err = 0xFFFFFFFF;

					for (u8 c = 0; c < 4; c++) {
						u8 ch = candidates[c];
						u32 err = 0;

						for (u8 py = 0; py < 4; py++) {
							for (u8 px = 0; px < 2; px++) {
								u32 idx = ((u32)ch * CHAR_SIG_STRIDE) + ((u32)py * 2u) + (u32)px;
								int diff = (int)block_l[py][px] - (int)charSig[idx];
								err += (u32)(diff * diff);
							}
						}

						if (err < min_err) {
							min_err = err;
							best_char = ch;
						}
					}

					*ptr++ = best_char;
				}
				nonSpaceCharsPrinted = true;
			} else {
				*ptr++ = ' ';
			}
		}
	}
	*ptr++ = '\0';
	print(frameBuffer);
	if (!nonSpaceCharsPrinted)
		print("\x1b[0;104;37m" STRING_DONUT_ERROR);
}
