namespace compat {
void SHA1_Update(void *);
void SHA1ish(void *);
void process(void *ctx) {
    SHA1_Update(ctx);
    SHA1ish(ctx);
}
void crypto_Rc4_apply(void *);
void crypto_3DES(void *);
void notmd5(void *);
void crypto_DESTROY_buffer(void *);
void inspect(void *ctx) {
    crypto_Rc4_apply(ctx);
    crypto_3DES(ctx);
    notmd5(ctx);
    crypto_DESTROY_buffer(ctx);
}
}
