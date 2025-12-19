#ifndef NPC_H
#define NPC_H

#include <string>
#include <fstream>
#include <memory>

enum class NPCType {
    KNIGHT,
    ELF,
    DRAGON
};

class Visitor;

class NPC {
protected:
    std::string name;
    double x, y;
    bool alive;
    NPCType type;

public:
    NPC(const std::string& name, double x, double y);
    virtual ~NPC() = default;

    std::string getName() const;
    NPCType getType() const;
    double getX() const;
    double getY() const;
    bool isAlive() const;

    void die();
    double distanceTo(const NPC& other) const;
    void move(int dx, int dy, int maxX, int maxY);

    virtual std::string getTypeString() const = 0;
    virtual bool canKill(NPC* other) = 0;
    virtual void accept(Visitor& visitor) = 0;

    void save(std::ofstream& file) const;
};

class Knight : public NPC {
public:
    Knight(const std::string& name, double x, double y);
    std::string getTypeString() const override;
    bool canKill(NPC* other) override;
    void accept(Visitor& visitor) override;
};

class Elf : public NPC {
public:
    Elf(const std::string& name, double x, double y);
    std::string getTypeString() const override;
    bool canKill(NPC* other) override;
    void accept(Visitor& visitor) override;
};

class Dragon : public NPC {
public:
    Dragon(const std::string& name, double x, double y);
    std::string getTypeString() const override;
    bool canKill(NPC* other) override;
    void accept(Visitor& visitor) override;
};

#endif
