/* Linux : les lectures deviennent des requêtes (« bio ») dans la file d'un périphérique. */
#include "../autre/noyau.h"

struct bio { uint64_t secteur; void *tampon; int ecriture; void (*fini)(struct bio *, int); };
struct file_disque { int (*soumettre)(struct bio *); };

static uint8_t disque_ram[64][512];

static int ram_soumettre(struct bio *b)
{
    int err = b->secteur < 64 ? 0 : -EINVAL;
    if (!err) {
        uint8_t *s = disque_ram[b->secteur], *t = b->tampon;
        for (int i = 0; i < 512; i++)
            if (b->ecriture) s[i] = t[i]; else t[i] = s[i];
    }
    b->fini(b, err);                        /* la fin est signalée par rappel */
    return err;
}

struct file_disque disque0;
void disque_init(void) { disque0.soumettre = ram_soumettre; }
