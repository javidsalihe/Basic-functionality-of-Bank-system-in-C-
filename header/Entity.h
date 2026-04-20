//
// Created by Javid Salihe on 14.03.25.
//

#ifndef ENTITY_H
#define ENTITY_H

class Entity {
    public:
    Entity();
    virtual void saveToFile() const = 0;  // Pure Virtual Function
    virtual void fileExistOrNot() const = 0;  // Pure Virtual Function
    virtual void inputDetails() = 0;  // Pure virtual function
    virtual void readLastIdFromFile() = 0;// Pure virtual function
    virtual void list() = 0;
    virtual ~Entity() {}  // Virtueller Destruktor für sicheres Löschen
};

#endif //ENTITY_H
