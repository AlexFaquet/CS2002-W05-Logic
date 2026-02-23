/*
 * Source file for implementation of the Clause declared in Clause.h
 */

#include "Clause.h"
// This file is where you should implement all the the functions declared in the Clause.h interface

//Added stddef to be able to use NULL.
#include <stddef.h>

/*
 * Clause.c
 * Key idea:
 *  - Clause stores a list of integrals (integers)
 *  - size tracks how many literals are currently in use
 * 
 * No dynamic allocation: everything is stored in fixed-size arrays
 */


Clause new_Clause() {
    Clause c;
    c.size = 0;
    return c;
}

bool addLiteral(Clause* this, int literal) {
    if (this == NULL) return false;
    if (literal == 0) return false;
    if (this->size >= MAX_LITERALS) return false;

    this->literals[this->size] = literal;
    this->size++;
    return true;
}

int getLiteral(Clause* this, int index) {
    if (this == NULL) return 0;
    if (index < 0 || index >= this->size) return 0;
    return (this->literals[index]);
}

int numberOfLiterals(Clause* this) {
    if (this == NULL) return 0;
    return this->size;
}

bool removeLiteral(Clause* this, int literal) {
    if (this == NULL) return false;
    bool removed = false;
    int i = 0;

    //while loop because size may shrink during iteration
    while (i < this->size) {
        if (this->literals[i] == literal) {
            removed = true;
            
            //Replace current element with last element
            this->literals[i] = this->literals[this->size - 1];
            
            //shrink
            this->size--;

            //don't increment i, we need to check the swapped-in element at i
        } else {
            i++;
        }
    }
    return removed;
}

bool containsLiteral(Clause* this, int literal) {
    if (this == NULL) return false;
    for (int i = 0; i < this->size; i++) {
        if (this->literals[i] == literal) return true;
    }
    return false;
}

bool isEmptyClause(Clause* this) {
    if (this == NULL) return true;
    return this->size == 0;
}

//A unit clause has exactly one literal
bool isUnitClause(Clause* this) {
    if (this == NULL) return false;
    return this->size == 1;
}