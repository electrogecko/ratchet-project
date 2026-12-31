// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DACB8 D_001DACB0 D_001DACB4

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u16 state[4], sample6[4], sample4[4];
    unsigned changes : 4;
    unsigned spare : 4;
    u8 stream[35];
    int cursor;
    char pad[408];
    int count, length;
} Packet;

typedef struct { char pad[460]; int reset; } Owner;
typedef struct { u8 data[20]; } Pose;

extern const Pose D_001DACB8;
extern const u8 D_0024654E[2], D_0024654C[2];
extern int D_001DACB0, D_001DACB4;
extern void memCopy_Metropolis(void *, const void *, int);
extern void bitstreamWriteBits_Metropolis(u8 *, int, int *, u8);

/* The player setup callback packs one of four records per invocation. */
void func_00534568(Owner *owner, const u8 *source, int mode, Packet *packet)
{
    int item, mark, prior, delta, changed, bit;

    if (owner->reset)
        source = D_001DACB8.data;
    item = packet->count % 4;
    memCopy_Metropolis(&packet->state[item], source + 2, 2);
    if (mode >= 8) {
        memCopy_Metropolis(&packet->sample6[item], source + 6, 2);
        memCopy_Metropolis(&packet->sample4[item], source + 4, 2);
    } else {
        memCopy_Metropolis(&packet->sample6[item], D_0024654E, 2);
        memCopy_Metropolis(&packet->sample4[item], D_0024654C, 2);
    }

    mark = packet->cursor;
    prior = 0xffff;
    if (item > 0)
        prior = packet->state[item - 1];

    changed = 0;
    delta = packet->state[item] ^ prior;
    for (bit = 0; bit < 16 && changed < 4; ++bit) {
        if ((delta >> bit) & 1) {
            if (changed)
                bitstreamWriteBits_Metropolis(packet->stream, 0, &packet->cursor, 1);
            bitstreamWriteBits_Metropolis(packet->stream, bit, &packet->cursor, 4);
            changed++;
        }
    }

    if (!changed) {
        register int flags __asm__("$4") = ((u8 *)packet)[24] & 15;
        packet->changes = flags & ~(1 << item);
    } else {
        if (changed >= 4) {
            /* Rewind the tentative bit indices and emit a complete value. */
            packet->cursor = mark;
            bitstreamWriteBits_Metropolis(packet->stream, packet->state[item] >> 12, &packet->cursor, 4);
            bitstreamWriteBits_Metropolis(packet->stream, 0, &packet->cursor, 1);
            bitstreamWriteBits_Metropolis(packet->stream, (packet->state[item] & 0xf00) >> 8, &packet->cursor, 4);
            bitstreamWriteBits_Metropolis(packet->stream, 0, &packet->cursor, 1);
            bitstreamWriteBits_Metropolis(packet->stream, (packet->state[item] & 0xf0) >> 4, &packet->cursor, 4);
            bitstreamWriteBits_Metropolis(packet->stream, 0, &packet->cursor, 1);
            bitstreamWriteBits_Metropolis(packet->stream, packet->state[item] & 15, &packet->cursor, 4);
        } else {
            bitstreamWriteBits_Metropolis(packet->stream, 1, &packet->cursor, 1);
        }
        {
            register int flags __asm__("$5") = ((u8 *)packet)[24];
            packet->changes = flags | (1 << item);
        }
    }

    if (!(++packet->count & 3)) {
        packet->length = packet->cursor;
        D_001DACB0 += packet->cursor + 4;
        D_001DACB4 += 4;
        packet->cursor = 0;
    } else
        packet->length = -1;
}
