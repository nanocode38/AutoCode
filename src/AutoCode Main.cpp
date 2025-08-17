#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
using namespace std;
bool isFile(const char *filename);
int main(void) {
    string inputFilename = ".\\input.txt";
    const char *configFilename = ".\\config.dat";
    if (!isFile(".\\input.txt")) {
        inputFilename = "..\\input.txt";
        configFilename = "..\\config.dat";
    }
    ifstream inputFile;
    inputFile.open(inputFilename);
    string str, line;
    while (getline(inputFile, line)) str += line + "\n";
    inputFile.close();
    freopen(configFilename, "r", stdin);
    double x;
    scanf ("%lf", &x);
    std::chrono::duration<double> sleep_duration(x);
    int n, m;
    scanf("%d%d", &n, &m);
    for (char &c : str) {
        if (c == '\n') {
            std::this_thread::sleep_for(sleep_duration);
            for (int i = 0; i <= m; ++i) printf("\n");
        }
        else {
            std::this_thread::sleep_for(sleep_duration);
            printf("%c", c);
            for (int i = 1; i <= n; ++i) printf(" ");
        }
    }
    return 0;
}
bool isFile(const char *filename) {
    FILE *code = fopen(filename, "r");
    if (code == NULL) return false;
    return true;
}
