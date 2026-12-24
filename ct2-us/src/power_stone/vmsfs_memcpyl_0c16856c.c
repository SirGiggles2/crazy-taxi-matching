/* @unit 0C16856C-0C16857C +r13 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/katana/vmsfs_memcpyl.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
void vmsfs_memcpyl(unsigned int *destination, const unsigned int *source, unsigned int bytes)
{
    bytes >>= 2;
    for (;;) {
        *destination = *source;
        ++source;
        ++destination;
        if (--bytes == 0) break;
    }
}
