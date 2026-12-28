#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

struct Packet { char cmd[64], label[64]; };
void read_commands(int fd, FILE *stream, const char *format, const char *input) {
    char line[64], data[64], payload[64], first[64], second[64];
    char file_cmd[64], parsed[64], untouched[64] = "safe";
    struct Packet packet = {0};
    fgets(line, sizeof line, stream);
    ssize_t count = read(fd, data, sizeof data);
    recv(fd, payload, sizeof payload, 0);
    scanf(format, first, second);
    fscanf(stream, "%63s", file_cmd);
    sscanf(input, "%63s", parsed);
    fgets(packet.cmd, sizeof packet.cmd, stream);
    system(line);
    system(data);
    system(payload);
    system(first);
    system(second);
    system(file_cmd);
    system(parsed);
    system(packet.cmd);
    system(packet.label);
    system(input);
    system(format);
    system(untouched);
    system(untouched + count);
}

void read_offset(void) {
    int offset;
    scanf("%d", &offset);
    system("true" + offset);
}

void read_suffix(int fd, int offset) {
    char buf[64], safe[64] = "safe";
    read(fd, &buf[offset], 1);
    system(buf);
    system(safe + offset);
}
