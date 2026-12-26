/* XNU : un périphérique bloc BSD reçoit un « buf » par sa fonction « strategy ». */
#include "../autre/noyau.h"

struct buf { uint64_t bloc; void *donnees; int lecture; int erreur; int fini; };
struct bdevsw { void (*strategy)(struct buf *); };

static uint8_t disque_ram[64][512];

static void ram_strategy(struct buf *b)
{
    b->erreur = b->bloc < 64 ? 0 : EINVAL;
    if (!b->erreur) {
        uint8_t *s = disque_ram[b->bloc], *d = b->donnees;
        for (int i = 0; i < 512; i++)
            if (b->lecture) d[i] = s[i]; else s[i] = d[i];
    }
    b->fini = 1;                            /* rôle de buf_biodone */
}

struct bdevsw disque0;
void disque_init(void) { disque0.strategy = ram_strategy; }
