#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

//multiple arg version of printing our results to user
#define PASS(testnum, test_name, arg1, arg2, expected, got) \
    printf("Test %d: %s(%s, %s) -> Expected: \"%s\", Got: \"%s\" [PASS]\n", testnum, test_name, arg1, arg2, expected, got)
#define FAIL(testnum, test_name, arg1, arg2, expected, got) \
    printf("Test %d: %s(%s, %s) -> Expected: \"%s\", Got: \"%s\"[FAIL]\n", testnum, test_name, arg1, arg2, expected, got)
//one arg edition
#define PASS_ONEARG(testnum, test_name, arg1, expected, got) \
    printf("Test %d: %s(%s) -> Expected: \"%s\", Got: \"%s\" [PASS]\n", testnum, test_name, arg1, expected, got)
#define FAIL_ONEARG(testnum, test_name, arg1, expected, got) \
    printf("Test %d: %s(%s) -> Expected: \"%s\", Got: \"%s\"[FAIL]\n", testnum, test_name, arg1, expected, got)

//convert.c functions
void oct_to_bin(const char *oct, char *out);
void oct_to_hex(const char *oct, char *out);
void hex_to_bin(const char *hex, char *out);
void to_sign_magnitude(int x, char *out);
void to_ones_complement(int x, char *out);
void to_twos_complement(int x, char *out);

int main(void) {
    //declaring some strings for comparision in parsing
    const char oct_to_binCommand[] = "oct_to_bin";
    const char oct_to_hexCommand[] = "oct_to_hex";
	const char hex_to_binCommand[] = "hex_to_bin";
    const char to_sign_magnitudeCommand[] = "to_sign_magnitude";
	const char to_ones_complementCommand[] = "to_ones_complement";

    //opening file
    FILE *file = fopen("a2_test.txt", "r");
    if (file == NULL) {
        printf("Error: File not found or could not open\n");
    }

    char line[256];
    int linenumber = 0;
    int passnum = 0;
    int failnum = 0;

    //parsing loop
    while (fgets(line, sizeof(line), file) != NULL) {
        //check for cases we do not want to continue reading on
        if (line[0] == '#') continue;
        if (line[0] == '\n') continue;
        if (line[0] == '\0') continue;

        //since this is a line with a test case parse out the initial phrase to find out what test we will be running
        char* functionName = strtok(line, " ");

        //oct_to_bin logic block
        if (!strcmp(functionName, oct_to_binCommand)) {
            char* firstArg = strtok(NULL, " ");
            char* result = strtok(NULL, " \t\r\n");
			char testResult[256];
			
            linenumber++;
            oct_to_bin(firstArg, testResult);
			//compare results
            if (!strcmp(testResult, result)) {
                PASS_ONEARG(linenumber, functionName, firstArg, result, testResult);
                passnum++;
            }
            else {
                FAIL_ONEARG(linenumber, functionName, firstArg, result, testResult);
                failnum++;
            }
        }
        //div_convert logic block
        else if (!strcmp(functionName, oct_to_hexCommand)){
            char* firstArg = strtok(NULL, " ");
            char* result = strtok(NULL, " \t\r\n");
			char testResult[256];
			
            linenumber++;
            oct_to_hex(firstArg, testResult);
			//compare results
            if (!strcmp(testResult, result)) {
                PASS_ONEARG(linenumber, functionName, firstArg, result, testResult);
                passnum++;
            }
            else {
                FAIL_ONEARG(linenumber, functionName, firstArg, result, testResult);
                failnum++;
            }
        }
		        //div_convert logic block
        else if (!strcmp(functionName, hex_to_binCommand)){
            char* firstArg = strtok(NULL, " ");
            char* result = strtok(NULL, " \t\r\n");
			char testResult[256];
			
            linenumber++;
            hex_to_bin(firstArg, testResult);
			//compare results
            if (!strcmp(testResult, result)) {
                PASS_ONEARG(linenumber, functionName, firstArg, result, testResult);
                passnum++;
            }
            else {
                FAIL_ONEARG(linenumber, functionName, firstArg, result, testResult);
                failnum++;
            }
        }
		        //div_convert logic block
        else if (!strcmp(functionName, to_sign_magnitudeCommand)){
            char* firstArg = strtok(NULL, " ");
            char* result = strtok(NULL, " \t\r\n");
			char testResult[256];
			
            linenumber++;
            to_sign_magnitude(atoi(firstArg), testResult);
			//compare results
            if (!strcmp(testResult, result)) {
                PASS_ONEARG(linenumber, functionName, firstArg, result, testResult);
                passnum++;
            }
            else {
                FAIL_ONEARG(linenumber, functionName, firstArg, result, testResult);
                failnum++;
            }
        }
		        //div_convert logic block
        else if (!strcmp(functionName, to_ones_complementCommand)){
            char* firstArg = strtok(NULL, " ");
            char* result = strtok(NULL, " \t\r\n");
			char testResult[256];
			
            linenumber++;
            to_ones_complement(atoi(firstArg), testResult);
			//compare results
            if (!strcmp(testResult, result)) {
                PASS_ONEARG(linenumber, functionName, firstArg, result, testResult);
                passnum++;
            }
            else {
                FAIL_ONEARG(linenumber, functionName, firstArg, result, testResult);
                failnum++;
            }
        }
        //to_twos_complement logic block by nature of being only other possible test case for this assignment
        else {
            linenumber++;

            //continue parsing
            char* firstArg = strtok(NULL, " ");
            char* result = strtok(NULL, " \t\r\n");

            //run conversion collect results
            char testResult[256];
            to_twos_complement(atoi(firstArg), testResult);

            //compare results to expected
            if (!strcmp(testResult, result)) {
                PASS_ONEARG(linenumber, functionName, firstArg, result, testResult);
                passnum++;
            }
            else {
                FAIL_ONEARG(linenumber, functionName, firstArg, result, testResult);
                failnum++;
            }

        }
    }

    //print out the final results of our test
    printf("\n\nSummary: %d / %d tests passed\n", passnum, linenumber);
    fclose(file);
}