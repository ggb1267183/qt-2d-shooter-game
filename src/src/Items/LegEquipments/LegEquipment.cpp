//
// Created by gerw on 8/20/24.
//

#include "LegEquipment.h"

LegEquipment::LegEquipment(QGraphicsItem *parent, const QString &pixmapPath) : Item(parent, pixmapPath) {
}

void LegEquipment::mountToParent() {
    Mountable::mountToParent();
    setScale(0.1); // Much smaller scale
    setPos(-20, -30); // Closer to character  
    setVisible(false); // Hide leg equipment icons for now
}
