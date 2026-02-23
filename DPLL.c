/*
 * DPLL.c
 * This is the source file where you will implement DPLL
 *
 *
 * DPLL solves a CNF formula (ClauseSet) by:
 * 1) If no clauses remain -> SAT (true)
 * 2) If an empty clause exists -> UNSAT (false)
 * 3) If a unit clause exists -> unit propagate (forced assignment)
 * 4) Otherwise -> choose a literal, branch (try true, else try false)
 */


#include "DPLL.h"

/*
 * Below here is where you can put any static (akin to "private") helper functions not listed in the module interface
 */

 /*
 * simplifyWithLiteral
 *
 *Apply an assignment "literal is TRUE" to the clause set.
 *
 * CNF simplification rules:
 *  - Any clause containing 'literal' becomes satisfied (TRUE),
 * so it can be removed from the ClauseSet
 * 
 * -Any clause containing '-literal' has that literal becomes FALSE,
 * so we remove '-literal' from that clause.
 * 
 * Example:
 *  clauses: (1 v 2) ^ (-1 v 3) ^ (-3 v 4)
 *  assign literal = 1 (meaning x1 = true)
 *      (1 v 2) removed entirely (already satisfied)
 *      (-1 v 3) becomes (3)
 *      (-3 v 4) unchanged
 */

 static void simplifyWithLiteral(ClauseSet* cs, int literal) {
    int i = 0;

    //We loop through clauses and potentiall remove them
    // Because we use swap-remove in removeClause, the clause at index i -
    // - might change when we remove one, so we carefully control i. 
    while (i < numberOfClauses(cs)) {
        Clause* c = getClause(cs, i);
        if (c == NULL) return;

        //If the clause is satisfied by this assignment, remove the whole clause
        if (containsLiteral(c, literal)) {
            removeClause(cs, i);
            //Do NOT increment i: a new clause has been swapped into index i
        } else {
            //Otherwise, remove the negated literal, because it is now false
            removeLiteral(c, -literal);
            i++;
        }
    }
 }

 /**
  * chooseLiteral
  * 
  * When DPLL has no unit clause to propagate, it must "guess" a literal.
  * There are many strategies (heuristics), but a simple correct one is:
  *     - Pick the first literal from the first clause.
  * 
  */
 static int chooseLiteral(ClauseSet* cs) {
    Clause* c0 = getClause(cs, 0);
    if (c0 == NULL) return 0;
    return getLiteral(c0, 0);
 }





/*
 * This is where you must implement all non-static (akin to "public") functions listed in the module interface
 */

bool DPLL(ClauseSet* this) {
    /**
     * Base case 1: if there are no clauses left, everything has been satisfied.
     * CNF with zero clauses is TRUE
     */
    if (isEmptyClauseSet(this)) return true;

    /**
     * Base Case 2: if any clause is empty, it cannot be satisfied
     * CNF with an empty clause is FALSE
     */
    if (containsEmptyClause(this)) return false;

    /**
     * Unit propagation:
     * If there is a unit clause (L), then L must be true.
     * So we simplify with L and recurse
     */
    int unitIdx = findUnitClause(this);
    if (unitIdx >= 0) {
        Clause* uc = getClause(this, unitIdx);
        int lit = getLiteral(uc, 0); // the only literal in the unit clause
        simplifyWithLiteral(this, lit);
        return DPLL(this);
    }

    /**
     * Otherwise we must make a decision (branch)
     * Pick some literal L and try:
     *  - L = true
     *  - if that fails, L = false
     */
    int lit = chooseLiteral(this);
    if (lit == 0) return false; // defensive: should not happen with valid data

    //Branch 1: assume lit is true
    ClauseSet csTrue = *this;
    simplifyWithLiteral(&csTrue, lit);
    if (DPLL(&csTrue)) return true; // if satisfiable, stop and return true

    //Branch 2: assume lit is false (i.e., -lit is true)
    ClauseSet csFalse = *this;
    simplifyWithLiteral(&csFalse, -lit);
    return DPLL(&csFalse);

}