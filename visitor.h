#ifndef VISITOR_H
#define VISITOR_H

class Knight;
class Elf;
class Dragon;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Knight*) = 0;
    virtual void visit(Elf*) = 0;
    virtual void visit(Dragon*) = 0;
};

#endif
