struct sockaddr {
    __attribute__((aligned(__BIGGEST_ALIGNMENT__))) unsigned short sa_family;
    char sa_data[0];
};

// translate
// target=wasm32-wasi
//
// pub const struct_sockaddr = extern struct {
//     sa_family: c_ushort align(16),
//     _sa_data: [0]u8,
