/* =============================================================================
 * AEGIS — sealer.c  (Partie 2 : Spoofing)
 *
 * Reproduit le sceau du Ministère. État :
 *   - Choix de phrase : RÉSOLU et VALIDÉ (43/43 images).            -> 100% sûr
 *   - Position        : structure décompilée, port à vérifier.      -> à valider
 *   - Rendu/police    : la police bitmap doit être EXTRAITE du binaire. -> TODO
 *
 * Dépendances (single-header, à télécharger à côté) :
 *   stb_image.h        https://github.com/nothings/stb/blob/master/stb_image.h
 *   stb_image_write.h  https://github.com/nothings/stb/blob/master/stb_image_write.h
 *
 * Compilation : cc -O2 sealer.c -o sealer -lm
 * Usage       : ./sealer <in.png> <out.png>
 *
 * BOUCLE DE VALIDATION (indispensable) :
 *   pour chaque image PUBLIQUE :
 *     ./ministry seal img.png ref.png
 *     ./sealer        img.png mine.png
 *     ./ministry verify img.png mine.png     # doit afficher VALID
 *   Itère sur la position/le rendu jusqu'à ce que les 160 passent.
 * ========================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

/* ---- Pool de phrases (décompilé/observé) -------------------------------- */
static const char *PHRASES[4] = {
    "42 is the answer",     /* index 0 : mediane grise < 64        */
    "On dit chocolatine",   /* index 1 : 64..127                   */
    "Fondue > Raclette",    /* index 2 : 128..191                  */
    "Vive le WASH",         /* index 3 : >= 192                    */
};

static int cmp_double(const void *a, const void *b) {
    double d = (*(const double *)a) - (*(const double *)b);
    return (d > 0) - (d < 0);
}

static int pick_phrase(const unsigned char *px, int W, int H, int ch) {
    int y0 = H / 2;                     /* moitie basse : lignes H/2 .. H-1 */
    int n  = W * (H - y0);
    double *grey = malloc((size_t)n * sizeof(double));
    int k = 0;
    for (int y = y0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            const unsigned char *p = px + ((size_t)y * W + x) * ch;
            grey[k++] = (p[0] + p[1] + p[2]) / 3.0;
        }
    }
    qsort(grey, n, sizeof(double), cmp_double);
    /* mediane : moyenne des deux centraux si n pair (comme le binaire) */
    double med = (n & 1) ? grey[n/2] : (grey[n/2 - 1] + grey[n/2]) * 0.5;
    free(grey);
    int idx = (int)(med / 64.0);
    if (idx > 3) idx = 3;
    if (idx < 0) idx = 0;
    return idx;
}

static double region_channel_mean(const unsigned char *px, int W, int H,
                                  int ch, int c /*0=R,1=G,2=B*/) {
    int rw = (int)(0.45 * W);
    int rh = (int)(0.35 * (H / 2));
    int y0 = H / 2;                    /* moitie basse */
    if (rw < 1) rw = 1;
    if (rh < 1) rh = 1;
    double sum = 0; long cnt = 0;
    for (int y = y0; y < y0 + rh && y < H; y++)
        for (int x = 0; x < rw && x < W; x++) {
            sum += px[((size_t)y * W + x) * ch + c];
            cnt++;
        }
    return cnt ? sum / (double)cnt : 0.0;
}

static void compute_position(const unsigned char *px, int W, int H, int ch,
                             int text_w, int text_h, int *out_x, int *out_y) {
    double mR = region_channel_mean(px, W, H, ch, 0);   /* feu -> x */
    double mB = region_channel_mean(px, W, H, ch, 2);   /* mer -> y */

    double vx = (42.0 + mR) / 14.0;     /* "42 additionné", /14 */
    double vy = (42.0 + mB) / 14.0;

    long ix = (long)vx;                 /* troncature (cast C, comme le binaire) */
    long iy = (long)vy;

    long cx = ix % 5;                   /* 0..4 */
    long cy = iy % 3;                   /* 0..2 */

    int free_x = W - text_w; if (free_x < 0) free_x = 0;
    int free_y = H - text_h; if (free_y < 0) free_y = 0;

    /* mapping cellule -> pixel (HYPOTHÈSE : à vérifier/corriger) */
    *out_x = (int)((long long)cx * free_x / 4);
    *out_y = (int)((long long)cy * free_y / 2);
}

static void render_text(unsigned char *px, int W, int H, int ch,
                        const char *text, int x, int y, int text_h) {
    (void)px; (void)W; (void)H; (void)ch; (void)text; (void)x; (void)y; (void)text_h;
    /* TODO : dessiner `text` avec la police du Ministère a (x,y),
       en ajoutant le delta de luminance flottant aux pixels des glyphes,
       clampé a [0,255]. */
    fprintf(stderr,
      "[sealer] RENDU NON IMPLEMENTE : phrase=\"%s\" pos=(%d,%d) h=%d\n"
      "         -> extraire la police bitmap du binaire (voir en-tete).\n",
      text, x, y, text_h);
}

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: %s <in.png> <out.png>\n", argv[0]); return 2; }

    int W, H, ch;
    unsigned char *px = stbi_load(argv[1], &W, &H, &ch, 0);
    if (!px) { fprintf(stderr, "echec lecture %s\n", argv[1]); return 1; }
    if (ch < 3) { fprintf(stderr, "image non RGB\n"); stbi_image_free(px); return 1; }

    /* 1. phrase (VALIDÉ) */
    int idx = pick_phrase(px, W, H, ch);
    const char *phrase = PHRASES[idx];

    /* 2. taille du texte : hauteur ~ 0.174*H (mesuré) ; largeur dépend de la police */
    int text_h = (int)(0.174 * H + 0.5);
    int text_w = (int)(strlen(phrase) * text_h * 0.55); /* approximatif, a caler */

    /* 3. position (STRUCTURE — a valider) */
    int x, y;
    compute_position(px, W, H, ch, text_w, text_h, &x, &y);

    /* 4. rendu (TODO police) */
    render_text(px, W, H, ch, phrase, x, y, text_h);

    /* 5. ecriture */
    if (!stbi_write_png(argv[2], W, H, ch, px, W * ch)) {
        fprintf(stderr, "echec ecriture %s\n", argv[2]); stbi_image_free(px); return 1;
    }
    fprintf(stderr, "[sealer] phrase=%d \"%s\"  pos=(%d,%d)  taille~%dx%d\n",
            idx, phrase, x, y, text_w, text_h);
    stbi_image_free(px);
    return 0;
}