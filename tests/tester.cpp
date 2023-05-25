#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <cstring>
#include <unistd.h>

using namespace std;


void generator(char * text) {
    const char * abeceda = "acdemnopstuwvyz1245#";
    int num_of_letters = rand() % 50;
    
    for (int i = 0; text[i] != '\0'; i++) {
        text[i] = '\0';
    }
            
    for (int i = 0; i < num_of_letters; i++) {
        text[i] = abeceda[rand() % strlen(abeceda)];
        if (rand() % 100 < 40) {
            i++;
            text[i] = ' ';
        }
    }
}




int main() {
    FILE* pipe = popen("valgrind --leak-check=full --track-origins=yes -s ./jarosto4", "w");
    if (!pipe) {
        cerr << "Error opening pipe to your_program." << endl;
        return EXIT_FAILURE;
    }
    
    srand(time(nullptr));

    char * randomData = new char[60];
    randomData[59] = '\0';

    sleep(3);
    
    for (int i = 0; i < 500; i++) {
        generator(randomData);
//        cout << randomData << endl;
        fprintf(pipe, "%s\n", randomData);
        usleep(10000);
        if (i % 10 == 0) {
            randomData[0] = 'y';
            randomData[1] = '\0';
            fprintf(pipe, "%s\n", randomData);
        }
    }

    randomData[0] = 'q';
    randomData[1] = '\0';

    fprintf(pipe, "%s\n", randomData);
    fprintf(pipe, "%s\n", randomData);
    fprintf(pipe, "%s\n", randomData);

    // Close the pipe
    fclose(pipe);
    
    delete [] randomData;

    return EXIT_SUCCESS;
}