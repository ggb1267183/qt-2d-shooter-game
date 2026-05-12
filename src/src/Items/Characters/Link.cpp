//
// Created by gerw on 8/20/24.
//

#include <memory>
#include "Link.h"
#include "../HeadEquipments/CapOfTheHero.h"
#include "../Armors/OldShirt.h"
#include "../LegEquipments/WellWornTrousers.h"

Link::Link(QGraphicsItem *parent, int playerId) : Character(parent, playerId) {
    headEquipment = new CapOfTheHero(this);
    legEquipment = new WellWornTrousers(this);
    
    // 使用新的护甲系统
    OldShirt* oldShirt = new OldShirt();
    setArmor(oldShirt);
    
    headEquipment->mountToParent();
    legEquipment->mountToParent();
}
