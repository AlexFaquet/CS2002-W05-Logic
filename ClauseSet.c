/*
 * Source file for implementation of the ClauseSet declared in ClauseSet.h
 */

#include "ClauseSet.h"

// This file is where you should implement all the the functions declared in the ClauseSet.h interface

/*
 * new_ClauseSet
 * Create an empty ClauseSet (no clauses).
 */
ClauseSet new_ClauseSet() {
    ClauseSet cs;
    cs.size = 0;
    return cs;
}


/*
 * addClause
 * Add a new Clause to the ClauseSet if there is room.
 *
 * Returns false if:
 *  - this is NULL
 *  - ClauseSet is at capacity
 */
bool addClause(ClauseSet* this, Clause clause) {
    if (this == NULL) return false;
    if (this->size >= MAX_CLAUSES) return false;

    this->clauses[this->size] = clause;
    this->size++;
    return true;
}

bool removeClause(ClauseSet* this, int index) {
    if (index < 0 || index >= this->size) return false;

    this->clauses[index] = this->clauses[this->size - 1];
    this->size--;
    return true;
}

Clause* getClause(ClauseSet* this, int index) {
    if (this == NULL) return NULL;
    if (index < 0 || index >= this->size) return NULL;
    return (&this->clauses[index]);
}

int numberOfClauses(ClauseSet* this) {
    if (this == NULL) return 0;
    return this->size;
}

bool isEmptyClauseSet(ClauseSet* this) {
    if (this == NULL) return true;
    return this->size == 0;
}

bool containsEmptyClause(ClauseSet* this) {
    if (this == NULL) return true;

    for (int i = 0; i < this->size; i++) {
        if (isEmptyClause(&this->clauses[i])) return true;
    }
    return false;
}


/*
 * findUnitClause
 * Return the index of any unit clause in the set.
 * If none exists, return -1.
 *
 * Unit propagation is a key DPLL step:
 *  - If (L) is a clause, then L must be true for the formula to be satisfiable.
 */
int findUnitClause(ClauseSet* this) {
    if (this == NULL) return -1;

    for (int i = 0; i < this->size; i++) {
        if(isUnitClause(&this->clauses[i])) return i;
    }
    return -1;
}



