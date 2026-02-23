/*
 * DPLLMain.c
 *
 * This file is for the main function
 */


#include "DPLL.h"
#include "DIMACS.h"
#include "stdbool.h"
#include "stdio.h"

/*
 * This is the main entry point to your program where you will set things up to call your DPLL function on a set of clauses in a DIMACS file.
 * Note: as mentioned in the handout, your main function should take the filename of the DIMACS file as the first command-line argument in argv below.
 */
int main(int argc, char *argv[]) {
    /**
     * Expect exactly one command-line argument: the CNF filename.
     * argc counts the program name as argv[0], so we need argc == 2
     */
    if (argc !=2) {
        printf("Input error");
        return 0;
    }

    /**
     * Open the DIMACS file using the provided parser helper.
     * DIMACS_open returns a DIMACS construct containing a FILE*
     */
    DIMACS dim = DIMACS_open(argv[1]);
    if (dim.stream == NULL) {
        printf("Input Error");
        return 0;
    }

    /**
     * Create an empty ClauseSet and ask the DIMACS parser to fill it.
     * If parsing fails (invalid format), we must print "Input Error"
     */
    ClauseSet cs = new_ClauseSet();
    if (!DIMACS_readClauses(&dim, &cs)) {
        DIMACS_close(&dim);
        printf("Input Error");
        return 0;
    }

    /**
     * Run DPLL on the clause set.
     * Returns true if satisfiable, false if not.
     */
    bool ans = DPLL(&cs);

    /**
     * CLean up file handle
     */
    DIMACS_close(&dim);

    /**
     * Print the required output exactly
     */
    printf(ans ? "true" : "false");
    return 0;
}


