#define SCALE(x) ((x) + 1)
#if defined(SCALE)
namespace image {
constexpr int width = SCALE(
    15);
}
#endif
