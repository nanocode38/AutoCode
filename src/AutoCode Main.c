#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

// 检查文件是否存在
int is_file_exists(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp) {
        fclose(fp);
        return 1;
    }
    return 0;
}

// 读取文件内容到动态内存
char* read_entire_file(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return NULL;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char *buffer = (char*)malloc(size + 1);
    if (!buffer) {
        fclose(fp);
        return NULL;
    }

    size_t read_bytes = fread(buffer, 1, size, fp);
    fclose(fp);

    if (read_bytes != size) {
        free(buffer);
        return NULL;
    }
    buffer[size] = '\0';
    return buffer;
}

// 跨平台毫秒级延时函数
void delay_ms(double milliseconds) {
#ifdef _WIN32
    Sleep((DWORD)(milliseconds));
#else
    struct timespec ts;
    ts.tv_sec = (time_t)(milliseconds / 1000);
    ts.tv_nsec = (long)((milliseconds - ts.tv_sec * 1000) * 1e6);
    nanosleep(&ts, NULL);
#endif
}

int main() {
    char input_path[256] = ".\\input.txt";
    const char *config_path = ".\\config.dat";

    // 检查文件路径
    if (!is_file_exists(input_path)) {
        strcpy(input_path, "..\\input.txt");
        config_path = "..\\config.dat";
    }

    // 读取文件内容
    char *content = read_entire_file(input_path);
    if (!content) {
        fprintf(stderr, "Unable to read the file: %s\n", input_path);
        return EXIT_FAILURE;
    }

    // 重定向标准输入到配置文件
    freopen(config_path, "r", stdin);

    double delay_time;
    int lines_after, spaces_after;
    
    // 读取配置参数
    if (scanf("%lf%d%d", &delay_time, &lines_after, &spaces_after) != 3) {
        fprintf(stderr, "Configuration file format error\n");
        return EXIT_FAILURE;
    }

    size_t content_length = strlen(content);
    for (size_t i = 0; i < content_length; i++) {
        char c = content[i];

        // 处理换行符
        if (c == '\n') {
            delay_ms(delay_time * 1000); // 转换为毫秒
            for (int j = 0; j <= lines_after; j++) {
                putchar('\n');
            }
        } else {
            delay_ms(delay_time * 1000);
            putchar(c);
            for (int j = 0; j < spaces_after; j++) {
                putchar(' ');
            }
        }
    }

    free(content);
    return EXIT_SUCCESS;
}