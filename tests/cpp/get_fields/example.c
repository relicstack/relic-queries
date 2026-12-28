struct Header {
    unsigned char version;
    unsigned char flags;
    unsigned int length;
};
union Word { unsigned int raw; unsigned char bytes[4]; };
struct Flags { unsigned int ready : 1; unsigned int code : 3; };
struct Empty;
