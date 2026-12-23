/* @unit 0C169868-0C169898 +r32 */
/* From FrescoFlacko/power-stone-2 dea4d1c, src/sdk/adx/sj_split_chunk.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
typedef struct {
    char *data;
    int size;
} Chunk;
/* manual: copy and split a typed chunk while retaining the original alias-sensitive reloads. */
void SJ_SplitChunk(Chunk *source, int size, Chunk *head, Chunk *tail)
{
    *head = *source;
    tail->size = head->size;
    if (head->size > size)
        head->size = size;
    tail->data = head->data + head->size;
    tail->size -= head->size;
}
