/*
 * File:    Participant.h
 * Author:  Joshua Barajas
 * Purpose: abstract base for anyone at the table
 */

#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <string>

class Participant {
protected:
    std::string name;
public:
    Participant(const std::string &n = "") : name(n) {}
    virtual ~Participant() {}

    const std::string &getName() const { return name; }

    virtual std::string role() const = 0;
    virtual std::string describe() const = 0;
};

#endif