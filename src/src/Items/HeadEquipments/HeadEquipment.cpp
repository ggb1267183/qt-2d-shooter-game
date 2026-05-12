//
// Created by gerw on 8/20/24.
//

#include "HeadEquipment.h"

HeadEquipment::HeadEquipment(QGraphicsItem *parent, const QString &pixmapPath) : Item(parent, pixmapPath) {
}

void HeadEquipment::mountToParent() {
    Mountable::mountToParent();
    setScale(0.1); // Much smaller scale
    setPos(-15, -100); // Closer to character
    setVisible(false); // Hide equipment icons for now
}
