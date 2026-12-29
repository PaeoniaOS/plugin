/* SPDX-License-Identifier: GPL-2.0-or-later */
/* SoC-agnostic test suite for ohos-cb1-hdr (SINK=generic & SINK=xring-o1):
 * Verifies CB1 2.3 engine identity, ETSI GS CCM 001 V1.1.1 64 reference vectors,
 * RPU NAL_UNSPEC62 round-trip synthesis/parsing, dm_present==0 ETSI 6.2.2 default
 * matrix/offset parity (CroqueMr/FFmpeg @ 69044a98), and ESSL 3.10 GLSL generation
 * without linking any SoC-specific hardware sink backend.
 */
#define _POSIX_C_SOURCE 200809L
#include "uniohos_cb1_hdr.h"
#include "etsi_ccm001_vectors.h"

#include <libavutil/bswap.h>
#include <libavutil/crc.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, msg); \
        return 1; \
    } \
} while (0)

typedef struct g_bw {
    uint8_t *buf;
    size_t cap;
    size_t bit_pos;
} g_bw_t;

static void gbw_bits(g_bw_t *bw, unsigned n, uint64_t val)
{
    for (unsigned i = 0; i < n; i++) {
        uint8_t bit = (uint8_t)((val >> (n - 1u - i)) & 1ULL);
        size_t pos = bw->bit_pos++;
        if ((pos >> 3) < bw->cap) {
            if ((pos & 7u) == 0u) bw->buf[pos >> 3] = 0u;
            bw->buf[pos >> 3] |= (uint8_t)(bit << (7u - (pos & 7u)));
        }
    }
}

static void gbw_ue(g_bw_t *bw, uint64_t val)
{
    uint64_t code = val + 1ULL;
    unsigned bits = 0u;
    for (uint64_t tmp = code; tmp > 0ULL; tmp >>= 1) bits++;
    for (unsigned i = 1u; i < bits; i++) gbw_bits(bw, 1u, 0ULL);
    gbw_bits(bw, bits, code);
}

static void gbw_se(g_bw_t *bw, int64_t val)
{
    uint64_t mapped = (val > 0) ? (uint64_t)(2 * val - 1) : (uint64_t)(-2 * val);
    gbw_ue(bw, mapped);
}

static size_t synth_dm_absent_nal62(uint8_t *out, size_t out_cap)
{
    uint8_t rbsp[256];
    memset(rbsp, 0, sizeof(rbsp));
    rbsp[0] = 0x19u;
    g_bw_t bw = { .buf = rbsp + 1u, .cap = sizeof(rbsp) - 8u, .bit_pos = 0u };

    gbw_bits(&bw, 6u, 2u);
    gbw_bits(&bw, 11u, 18u);
    gbw_bits(&bw, 4u, 2u);
    gbw_bits(&bw, 4u, 0u);
    gbw_bits(&bw, 1u, 1u);
    gbw_bits(&bw, 1u, 0u);
    gbw_bits(&bw, 2u, 0u);
    gbw_ue(&bw, 23u);
    gbw_bits(&bw, 2u, 1u);
    gbw_bits(&bw, 1u, 0u);
    gbw_ue(&bw, 2u);
    gbw_ue(&bw, 2u);
    gbw_ue(&bw, 4u);
    gbw_bits(&bw, 1u, 0u);
    gbw_bits(&bw, 3u, 0u);
    gbw_bits(&bw, 1u, 0u);
    gbw_bits(&bw, 1u, 1u); /* disable_residual_flag = 1 */
    gbw_bits(&bw, 1u, 0u); /* dm_present = 0 */
    gbw_bits(&bw, 1u, 0u);
    gbw_ue(&bw, 0u);
    gbw_ue(&bw, 0u);
    gbw_ue(&bw, 0u);
    for (int c = 0; c < 3; c++) {
        gbw_ue(&bw, 0u);
        gbw_bits(&bw, 10u, 0u);
        gbw_bits(&bw, 10u, 1023u);
    }
    gbw_ue(&bw, 0u);
    gbw_ue(&bw, 0u);
    for (int c = 0; c < 3; c++) {
        gbw_ue(&bw, 0u);
        gbw_ue(&bw, 0u);
        gbw_bits(&bw, 1u, 0u);
        gbw_se(&bw, 0);
        gbw_bits(&bw, 23u, 0u);
        gbw_se(&bw, 1);
        gbw_bits(&bw, 23u, 0u);
    }
    while ((bw.bit_pos & 7u) != 0u) gbw_bits(&bw, 1u, 0u);

    size_t plen = bw.bit_pos >> 3;
    const AVCRC *tbl = av_crc_get_table(AV_CRC_32_IEEE);
    uint32_t crc = av_bswap32(av_crc(tbl, UINT32_MAX, rbsp + 1u, plen));
    size_t rlen = 1u + plen;
    rbsp[rlen++] = (uint8_t)(crc >> 24);
    rbsp[rlen++] = (uint8_t)(crc >> 16);
    rbsp[rlen++] = (uint8_t)(crc >> 8);
    rbsp[rlen++] = (uint8_t)(crc & 0xFFu);
    rbsp[rlen++] = 0x80u;

    size_t pos = 0u;
    if (out_cap < rlen + 16u) return 0u;
    out[pos++] = 0x00u; out[pos++] = 0x00u; out[pos++] = 0x00u; out[pos++] = 0x01u;
    out[pos++] = 0x7Cu; out[pos++] = 0x01u;
    int zc = 0;
    for (size_t i = 0; i < rlen; i++) {
        if (zc == 2 && rbsp[i] <= 3u) {
            out[pos++] = 0x03u;
            zc = 0;
        }
        out[pos++] = rbsp[i];
        zc = (rbsp[i] == 0u) ? (zc + 1) : 0;
    }
    return pos;
}

static void fill_bt2020_color(AVDOVIColorMetadata *c)
{
    static const int16_t ycc[9] = {9574, 0, 13802, 9574, -1540, -5348, 9574, 17610, 0};
    static const uint16_t lms[9] = {7222, 8771, 390, 2654, 12430, 1300, 0, 422, 15962};
    for (int i = 0; i < 9; i++) {
        c->ycc_to_rgb_matrix[i] = (AVRational){ycc[i], 8192};
        c->rgb_to_lms_matrix[i] = (AVRational){lms[i], 16384};
    }
    c->ycc_to_rgb_offset[0] = (AVRational){1, 16};
    c->ycc_to_rgb_offset[1] = (AVRational){1, 2};
    c->ycc_to_rgb_offset[2] = (AVRational){1, 2};
    c->signal_eotf = 65535;
    c->signal_bit_depth = 12;
    c->signal_color_space = 0;
    c->signal_chroma_format = 0;
    c->signal_full_range_flag = 1;
    c->source_min_pq = 7;
    c->source_max_pq = 3696;
    c->source_diagonal = 42;
}

int main(void)
{
    CHECK(strcmp(dijun_cb1_engine_string(), "CB1 2.3") == 0, "expected CB1 2.3 engine version");
    CHECK(strcmp(cb1_circuit_version(CB1_SDR_HDR10), "CB1-SDRHDR10.1.0") == 0, "CB1 2.3 CB1_SDR_HDR10 version");
    CHECK(strcmp(cb1_circuit_version(CB1_SDR_DV), "CB1-SDRDVR.1.1") == 0, "CB1 2.3 CB1_SDR_DV version");
    CHECK(strcmp(cb1_circuit_version(CB1_SDR_LLDV), "CB1-SDRLLDV.1.2") == 0, "CB1 2.3 CB1_SDR_LLDV version");
    CHECK(strcmp(cb1_circuit_version(CB1_HDR10_LLDV), "CB1-HDR10LLDV.1.2") == 0, "CB1 2.3 CB1_HDR10_LLDV version");
    CHECK(strcmp(cb1_circuit_version(CB1_HDR10PLUS_LLDV), "CB1-HDR10PLLDV.1.2") == 0, "CB1 2.3 CB1_HDR10PLUS_LLDV version");
    CHECK(strcmp(cb1_circuit_version(CB1_HLG_LLDV), "CB1-HLGLLDV.1.2") == 0, "CB1 2.3 CB1_HLG_LLDV version");
    CHECK(strcmp(cb1_circuit_version(CB1_DV_DV_LLDV), "CB1-DVLLDV.1.5") == 0, "CB1 2.3 CB1_DV_DV_LLDV version");
    CHECK(PL_HAVE_CB1_MASTER_REFERENCE == 2, "expected PL_HAVE_CB1_MASTER_REFERENCE == 2");

    const size_t nvec = sizeof(etsi_ccm001_vectors) / sizeof(etsi_ccm001_vectors[0]);
    for (size_t i = 0; i < nvec; i++) {
        const struct etsi_ccm001_vector *v = &etsi_ccm001_vectors[i];
        size_t bytes = 0;
        AVDOVIMetadata *m = av_dovi_metadata_alloc(&bytes);
        CHECK(m != NULL, "av_dovi_metadata_alloc");
        AVDOVIRpuDataHeader *h = av_dovi_get_header(m);
        AVDOVIDataMapping *map = av_dovi_get_mapping(m);
        fill_bt2020_color(av_dovi_get_color(m));
        h->rpu_type = 2;
        h->vdr_rpu_profile = 1;
        h->bl_bit_depth = 10;
        h->el_bit_depth = 10;
        h->vdr_bit_depth = (uint8_t)v->depth;
        h->coef_log2_denom = 23;
        h->disable_residual_flag = 0;
        map->nlq_method_idc = AV_DOVI_NLQ_LINEAR_DZ;
        map->num_x_partitions = 1;
        map->num_y_partitions = 1;
        for (int c = 0; c < 3; c++) {
            map->curves[c].num_pivots = 2;
            map->curves[c].pivots[0] = 0;
            map->curves[c].pivots[1] = 1023;
            map->curves[c].mapping_idc[0] = AV_DOVI_MAPPING_POLYNOMIAL;
            map->curves[c].poly_order[0] = 1;
            map->curves[c].poly_coef[0][1] = INT64_C(1) << 23;
            map->nlq[c].nlq_offset = 512;
            map->nlq[c].vdr_in_max = 131072;
            map->nlq[c].linear_deadzone_slope = 8192;
            map->nlq[c].linear_deadzone_threshold = 4096;
        }
        int comp = v->method ? 1 : 0;
        map->curves[comp].mapping_idc[0] = v->method ? AV_DOVI_MAPPING_MMR : AV_DOVI_MAPPING_POLYNOMIAL;
        if (!v->method) {
            map->curves[comp].poly_order[0] = (uint8_t)v->order;
            map->curves[comp].poly_coef[0][0] = v->coeff[0];
            map->curves[comp].poly_coef[0][1] = v->coeff[1];
            map->curves[comp].poly_coef[0][2] = v->coeff[2];
        } else {
            map->curves[comp].mmr_order[0] = (uint8_t)v->order;
            map->curves[comp].mmr_constant[0] = v->coeff[0];
            for (int o = 0; o < v->order; o++) {
                for (int t = 0; t < 7; t++) {
                    map->curves[comp].mmr_coef[0][o][t] = v->coeff[1 + o * 7 + t];
                }
            }
        }
        struct pl_cb1_dovi_reference ref;
        CHECK(cb1_master_reference_map(&ref, m, bytes, true) == CB1_MASTER_READY, "cb1_master_reference_map");
        uint16_t bl[3] = {(uint16_t)v->bl[0], (uint16_t)v->bl[1], (uint16_t)v->bl[2]};
        uint16_t pred = dijun_cb1_reshape_component(&ref, comp, bl);
        int32_t res = dijun_cb1_nlq_residual(&ref, comp, (uint16_t)v->el);
        uint16_t got = dijun_cb1_reconstruct_sample(pred, res, (uint8_t)v->depth);
        av_free(m);
        CHECK(got == v->expected, "ETSI vector mismatch");
    }

    /* Verify dm_present == 0 ETSI GS CCM 001 clause 6.2.2 default matrix & offsets
     * plus clean downstream boundary behavior across CB1 core & synthesizer. */
    uint8_t dm0_nal[512];
    size_t dm0_len = synth_dm_absent_nal62(dm0_nal, sizeof(dm0_nal));
    CHECK(dm0_len > 16u, "synth_dm_absent_nal62");
    AVDOVIMetadata *dm0_parsed = NULL;
    size_t dm0_bytes = 0;
    dijun_hdr_profile_t dm0_prof = DIJUN_HDR_PROFILE_UNKNOWN;
    CHECK(dijun_cb1_parse_rpu_nal62(dm0_nal, dm0_len, &dm0_parsed, &dm0_bytes, &dm0_prof), "parse dm_present==0");
    CHECK(dm0_prof == DIJUN_HDR_PROFILE_8_1, "dm_present==0 expected Profile 8.1");
    CHECK(dm0_parsed->num_ext_blocks == 0, "dm_present==0 expected 0 ext blocks");
    const AVDOVIColorMetadata *dc = av_dovi_get_color(dm0_parsed);
    static const int16_t exp_ycc[9] = {9575, 0, 14742, 9575, -1754, -4383, 9575, 17372, 0};
    static const int16_t exp_lms[9] = {5845, 9702, 837, 2568, 12256, 1561, 0, 679, 15705};
    for (int i = 0; i < 9; i++) {
        CHECK(dc->ycc_to_rgb_matrix[i].num == exp_ycc[i] && dc->ycc_to_rgb_matrix[i].den == 8192,
              "dm_present==0 default ycc_to_rgb_matrix mismatch");
        CHECK(dc->rgb_to_lms_matrix[i].num == exp_lms[i] && dc->rgb_to_lms_matrix[i].den == 16384,
              "dm_present==0 default rgb_to_lms_matrix mismatch");
    }
    CHECK(dc->ycc_to_rgb_offset[0].num == 1 && dc->ycc_to_rgb_offset[0].den == 16, "dm_present==0 offset[0] != 1/16");
    CHECK(dc->ycc_to_rgb_offset[1].num == 1 && dc->ycc_to_rgb_offset[1].den == 2, "dm_present==0 offset[1] != 1/2");
    CHECK(dc->ycc_to_rgb_offset[2].num == 1 && dc->ycc_to_rgb_offset[2].den == 2, "dm_present==0 offset[2] != 1/2");
    CHECK(dc->signal_eotf == 39322u && dc->signal_bit_depth == 14u, "dm_present==0 default signal EOTF/depth mismatch");
    CHECK(dc->source_min_pq == 62u && dc->source_max_pq == 3696u, "dm_present==0 default source PQ bounds mismatch");

    /* Downstream CB1 contract checks for dm_present == 0 (no L1/L2/L5/L6 & non-PQ default EOTF):
     * - cb1_master_reference_map must cleanly return CB1_MASTER_UNSUPPORTED
     * - dvbridge_prepare_output must cleanly return NULL (requires ext blocks)
     * - cmv4_tonemap_rgb must stay finite and safe
     * - synthesize -> parse round-trip must preserve negative green chroma matrix & offsets */
    struct pl_cb1_dovi_reference dm0_ref;
    CHECK(cb1_master_reference_map(&dm0_ref, dm0_parsed, dm0_bytes, false) == CB1_MASTER_UNSUPPORTED,
          "dm_present==0 master_reference_map expected CB1_MASTER_UNSUPPORTED");
    struct dvbridge_context *dm0_ctx = dvbridge_create();
    CHECK(dm0_ctx != NULL, "dvbridge_create for dm0");
    struct dvbridge_geometry dm0_geom = {
        .source_width = 128, .source_height = 64,
        .x = 0, .y = 0, .width = 128, .height = 64,
        .target_width = 128, .target_height = 64
    };
    CHECK(dvbridge_prepare_output(dm0_ctx, dm0_parsed, dm0_bytes, 0.04, dm0_geom, false, true) == NULL,
          "dm_present==0 dvbridge_prepare_output expected NULL");
    dvbridge_destroy(dm0_ctx);

    dijun_hdr_tonemap_cfg_t dm0_tm_cfg = {
        .target_peak_nits = 1000.0, .target_black_nits = 0.0,
        .target_gamut = DVBRIDGE_GAMUT_BT2020,
        .enable_cmv29_l2 = true, .enable_cmv40_l3_l8 = true
    };
    double dm0_in[3] = {0.5, 0.5, 0.5}, dm0_out[3] = {0.0, 0.0, 0.0};
    bool dm0_cm4 = true;
    CHECK(dijun_cb1_cmv4_tonemap_rgb(dm0_parsed, dm0_bytes, &dm0_tm_cfg, dm0_in, dm0_out, &dm0_cm4),
          "dm_present==0 tonemap_rgb failed");
    CHECK(!dm0_cm4 && isfinite(dm0_out[0]) && isfinite(dm0_out[1]) && isfinite(dm0_out[2]),
          "dm_present==0 tonemap_rgb output invalid");

    uint8_t dm0_resynth[512];
    size_t dm0_resynth_len = dijun_cb1_synthesize_rpu_nal62(dm0_parsed, dm0_bytes, dm0_resynth, sizeof(dm0_resynth));
    CHECK(dm0_resynth_len > 16u, "dm_present==0 re-synthesize failed");
    AVDOVIMetadata *dm0_rt = NULL;
    size_t dm0_rt_bytes = 0;
    CHECK(dijun_cb1_parse_rpu_nal62(dm0_resynth, dm0_resynth_len, &dm0_rt, &dm0_rt_bytes, NULL),
          "dm_present==0 round-trip parse failed");
    const AVDOVIColorMetadata *dc_rt = av_dovi_get_color(dm0_rt);
    CHECK(dc_rt->ycc_to_rgb_matrix[4].num == -1754 && dc_rt->ycc_to_rgb_matrix[5].num == -4383,
          "dm_present==0 round-trip green chroma sign lost");
    CHECK(dc_rt->ycc_to_rgb_offset[0].num == 1 && dc_rt->ycc_to_rgb_offset[0].den == 16 &&
          dc_rt->ycc_to_rgb_offset[1].num == 1 && dc_rt->ycc_to_rgb_offset[1].den == 2,
          "dm_present==0 round-trip offsets lost");
    av_free(dm0_rt);
    av_free(dm0_parsed);

    size_t mbytes = 0;
    AVDOVIMetadata *m = av_dovi_metadata_alloc(&mbytes);
    CHECK(m != NULL, "alloc rpu meta");
    AVDOVIRpuDataHeader *hdr = av_dovi_get_header(m);
    AVDOVIDataMapping *mp = av_dovi_get_mapping(m);
    fill_bt2020_color(av_dovi_get_color(m));
    hdr->rpu_type = 2;
    hdr->rpu_format = 18;
    hdr->vdr_rpu_profile = 1;
    hdr->coef_log2_denom = 23;
    hdr->bl_bit_depth = 10;
    hdr->el_bit_depth = 10;
    hdr->vdr_bit_depth = 12;
    mp->nlq_method_idc = AV_DOVI_NLQ_LINEAR_DZ;
    mp->num_x_partitions = 1;
    mp->num_y_partitions = 1;
    for (int c = 0; c < 3; c++) {
        mp->curves[c].num_pivots = 2;
        mp->curves[c].pivots[0] = 0;
        mp->curves[c].pivots[1] = 1023;
        mp->curves[c].mapping_idc[0] = AV_DOVI_MAPPING_POLYNOMIAL;
        mp->curves[c].poly_order[0] = 1;
        mp->curves[c].poly_coef[0][1] = INT64_C(1) << 23;
        mp->nlq[c].nlq_offset = 512;
        mp->nlq[c].vdr_in_max = 1048576;
        mp->nlq[c].linear_deadzone_slope = 8192;
        mp->nlq[c].linear_deadzone_threshold = 4096;
    }

    uint8_t nal[1024];
    size_t nal_len = dijun_cb1_synthesize_rpu_nal62(m, mbytes, nal, sizeof(nal));
    CHECK(nal_len > 16u, "synthesize_rpu_nal62");
    AVDOVIMetadata *parsed = NULL;
    size_t parsed_bytes = 0;
    dijun_hdr_profile_t prof = DIJUN_HDR_PROFILE_UNKNOWN;
    CHECK(dijun_cb1_parse_rpu_nal62(nal, nal_len, &parsed, &parsed_bytes, &prof), "parse_rpu_nal62");
    CHECK(prof == DIJUN_HDR_PROFILE_7_FEL, "expected Profile 7 FEL");

    struct pl_cb1_dovi_reference ref;
    CHECK(cb1_master_reference_map(&ref, parsed, parsed_bytes, true) == CB1_MASTER_READY, "map parsed rpu");
    char glsl[4096];
    size_t glen = dijun_cb1_generate_essl310_fel_shader(&ref, false, glsl, sizeof(glsl));
    CHECK(glen > 200u && strstr(glsl, "#version 310 es") != NULL, "generate_essl310_fel_shader");

    /* CB1 2.3 API unit tests: dvbridge_mode_native_reference, dvbridge_lldv_trim_gamut,
     * dvbridge_curve_controls_validate, dvbridge_curve_validate, dvbridge_candidate_color. */
    CHECK(dvbridge_mode_native_reference(DVBRIDGE_MODE_MASTER_REFERENCE), "native_reference MASTER");
    CHECK(dvbridge_mode_native_reference(DVBRIDGE_MODE_REFERENCE_COMPACT), "native_reference COMPACT");
    CHECK(!dvbridge_mode_native_reference(DVBRIDGE_MODE_PLAYER_LED), "native_reference rejects PLAYER_LED");

    const double p3_grid[6] = {174 / 256.0, 82 / 256.0, 68 / 256.0, 177 / 256.0, 38 / 256.0, 15 / 256.0};
    const double bt2020_grid[6] = {181 / 256.0, 75 / 256.0, 44 / 256.0, 204 / 256.0, 34 / 256.0, 12 / 256.0};
    const double custom_grid[6] = {180 / 256.0, 75 / 256.0, 44 / 256.0, 204 / 256.0, 34 / 256.0, 12 / 256.0};
    CHECK(dvbridge_lldv_trim_gamut(p3_grid) == DVBRIDGE_GAMUT_P3_D65, "lldv_trim_gamut P3");
    CHECK(dvbridge_lldv_trim_gamut(bt2020_grid) == DVBRIDGE_GAMUT_BT2020, "lldv_trim_gamut BT2020");
    CHECK(dvbridge_lldv_trim_gamut(custom_grid) == DVBRIDGE_GAMUT_UNSET, "lldv_trim_gamut custom -> UNSET");

    struct dvbridge_curve_config curve = {
        .revision = 1,
        .source_hdr = true,
        .output_hdr10 = true,
        .target_nits = 1000.0f,
        .sdr_white_nits = 100.0f,
        .num_points = 3,
        .points = {
            {0.0f, 0.0f},
            {100.0f, 100.0f},
            {10000.0f, 1000.0f},
        },
        .sdr_gamma = 2.4f,
        .black_nits = 0.005f,
        .gamut = DVBRIDGE_GAMUT_BT2020,
    };
    CHECK(dvbridge_curve_controls_validate(&curve), "valid curve controls");
    CHECK(dvbridge_curve_validate(&curve), "valid curve");
    CHECK(dvbridge_curve_active(&curve), "curve with num_points=3 must be active");
    CHECK(!dvbridge_curve_controls_validate(NULL), "NULL curve controls rejected");
    CHECK(!dvbridge_curve_validate(NULL), "NULL curve rejected");

    struct dvbridge_curve_config bad_curve = curve;
    bad_curve.num_points = 1;
    CHECK(!dvbridge_curve_controls_validate(&bad_curve), "single-point curve rejected");
    bad_curve = curve;
    bad_curve.points[1].output_nits = 1500.0f; /* exceeds target_nits */
    CHECK(!dvbridge_curve_validate(&bad_curve), "curve exceeding target_nits rejected");
    bad_curve = curve;
    bad_curve.sdr_gamma = 1.2f;
    CHECK(!dvbridge_curve_controls_validate(&bad_curve), "out-of-range sdr_gamma rejected");
    bad_curve = curve;
    bad_curve.num_points = 0;
    CHECK(dvbridge_curve_validate(&bad_curve), "empty curve remains valid");
    CHECK(!dvbridge_curve_active(&bad_curve), "empty curve must be inactive");

    /* Verify dvbridge_candidate_color() on a prepared TV-led candidate and NULL guard */
    struct dvbridge_carrier_color cc = {0};
    CHECK(!dvbridge_candidate_color(NULL, &cc), "dvbridge_candidate_color NULL candidate rejected");
    size_t cbytes = 0;
    AVDOVIMetadata *cm = av_dovi_metadata_alloc(&cbytes);
    CHECK(cm != NULL, "alloc candidate metadata");
    AVDOVIRpuDataHeader *ch = av_dovi_get_header(cm);
    AVDOVIDataMapping *cmp = av_dovi_get_mapping(cm);
    fill_bt2020_color(av_dovi_get_color(cm));
    ch->rpu_type = 2; ch->rpu_format = 18; ch->vdr_rpu_profile = 1;
    ch->coef_log2_denom = 23; ch->bl_bit_depth = 10; ch->el_bit_depth = 10; ch->vdr_bit_depth = 12;
    ch->disable_residual_flag = 1;
    cmp->nlq_method_idc = AV_DOVI_NLQ_NONE;
    for (int c = 0; c < 3; c++) {
        cmp->curves[c].num_pivots = 2;
        cmp->curves[c].pivots[0] = 0;
        cmp->curves[c].pivots[1] = 1023;
        cmp->curves[c].mapping_idc[0] = AV_DOVI_MAPPING_POLYNOMIAL;
        cmp->curves[c].poly_order[0] = 1;
        cmp->curves[c].poly_coef[0][1] = INT64_C(1) << 23;
    }
    cm->num_ext_blocks = 2;
    AVDOVIDmData *cl1 = av_dovi_get_ext(cm, 0);
    cl1->level = 1; cl1->l1.min_pq = 7; cl1->l1.avg_pq = 2000; cl1->l1.max_pq = 3696;
    AVDOVIDmData *cl6 = av_dovi_get_ext(cm, 1);
    cl6->level = 6; cl6->l6.max_luminance = 4000; cl6->l6.min_luminance = 50;
    cl6->l6.max_cll = 3200; cl6->l6.max_fall = 450;
    struct dvbridge_context *cctx = dvbridge_create();
    CHECK(cctx != NULL, "dvbridge_create for candidate_color");
    struct dvbridge_geometry cgeom = {
        .source_width = 3840, .source_height = 2160,
        .x = 0, .y = 0, .width = 3840, .height = 2160,
        .target_width = 3840, .target_height = 2160
    };
    struct dvbridge_candidate *cand = dvbridge_prepare_output(cctx, cm, cbytes, 0.04, cgeom, false, true);
    CHECK(cand != NULL, "dvbridge_prepare_output for candidate_color");
    CHECK(dvbridge_candidate_color(cand, &cc), "dvbridge_candidate_color valid candidate");
    CHECK(!dvbridge_candidate_color(cand, NULL), "dvbridge_candidate_color NULL output rejected");
    CHECK(isfinite(cc.nonlinear[0][0]) && cc.nonlinear[0][0] > 0.5f &&
          isfinite(cc.linear[2][2]) && cc.linear[2][2] > 0.5f &&
          fabsf(cc.offset[0] - (1.0f / 16.0f)) < 1e-4f,
          "dvbridge_candidate_color matrix/offset sanity");
    dvbridge_candidate_destroy(cand);
    dvbridge_destroy(cctx);
    av_free(cm);

    av_free(parsed);
    av_free(m);
    printf("PASS test_cb1_generic_core (engine=%s, etsi_vectors=64/64, dm_present0=OK, rpu_nal62=OK, cb1_23_apis=OK, essl310=%zuB)\n",
           dijun_cb1_engine_string(), glen);
    return 0;
}
