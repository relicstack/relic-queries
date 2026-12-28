#include <stdlib.h>
void MD5_Init(void *);
void DESTROY_buffer(void *);
void SHA256_Update(void *);
void legacy(void *ctx) {
    MD5_Init(ctx);
    DESTROY_buffer(ctx);
    SHA256_Update(ctx);
    (void)rand(); (void)rand();
}
void mbedtls_md5(void *);
void mbedtls_md5_init(void *);
void checksum_md5ish(void *);
void legacy_rng(void *ctx, unsigned *seed) {
    (void)rand_r(seed);
    mbedtls_md5(ctx);
    mbedtls_md5_init(ctx);
    checksum_md5ish(ctx);
}
