QT += core gui widgets
CONFIG += c++17

TARGET = qt_programming_2024
TEMPLATE = app

# 源文件
SOURCES += \
    src/main.cpp \
    src/MyGame.cpp \
    src/Items/Item.cpp \
    src/Items/Mountable.cpp \
    src/Items/Characters/Character.cpp \
    src/Items/Characters/Link.cpp \
    src/Items/Armors/Armor.cpp \
    src/Items/Armors/Hat.cpp \
    src/Items/Armors/Helmet.cpp \
    src/Items/Armors/OldShirt.cpp \
    src/Items/Armors/FlamebreakerArmor.cpp \
    src/Items/HeadEquipments/HeadEquipment.cpp \
    src/Items/HeadEquipments/CapOfTheHero.cpp \
    src/Items/LegEquipments/LegEquipment.cpp \
    src/Items/LegEquipments/WellWornTrousers.cpp \
    src/Scenes/Scene.cpp \
    src/Scenes/BattleScene.cpp \
    src/Items/Maps/Map.cpp \
    src/Items/Maps/Battlefield.cpp \
    src/Items/Maps/Terrain.cpp \
    src/Items/Maps/Platform.cpp \
    src/Items/Effects/Projectile.cpp \
    src/Items/Effects/WeaponEffects.cpp \
    src/Items/Weapons/Weapon.cpp \
    src/Items/Weapons/Fist.cpp \
    src/Items/Weapons/Knife.cpp \
    src/Items/Weapons/Ball.cpp \
    src/Items/Weapons/Rifle.cpp \
    src/Items/Weapons/SniperRifle.cpp \
    src/Items/Drops/ItemDrop.cpp \
    src/Items/Drops/DropManager.cpp \
    src/Items/Medical/MedicalItem.cpp \
    src/UI/UIManager.cpp

# 头文件
HEADERS += \
    src/MyGame.h \
    src/Items/Item.h \
    src/Items/Mountable.h \
    src/Items/Characters/Character.h \
    src/Items/Characters/Link.h \
    src/Items/Armors/Armor.h \
    src/Items/Armors/Hat.h \
    src/Items/Armors/Helmet.h \
    src/Items/Armors/OldShirt.h \
    src/Items/Armors/FlamebreakerArmor.h \
    src/Items/HeadEquipments/HeadEquipment.h \
    src/Items/HeadEquipments/CapOfTheHero.h \
    src/Items/LegEquipments/LegEquipment.h \
    src/Items/LegEquipments/WellWornTrousers.h \
    src/Scenes/Scene.h \
    src/Scenes/BattleScene.h \
    src/Items/Maps/Map.h \
    src/Items/Maps/Battlefield.h \
    src/Items/Maps/Terrain.h \
    src/Items/Maps/Platform.h \
    src/Items/Effects/Projectile.h \
    src/Items/Effects/WeaponEffects.h \
    src/Items/Weapons/Weapon.h \
    src/Items/Weapons/Fist.h \
    src/Items/Weapons/Knife.h \
    src/Items/Weapons/Ball.h \
    src/Items/Weapons/Rifle.h \
    src/Items/Weapons/SniperRifle.h \
    src/Items/Drops/ItemDrop.h \
    src/Items/Drops/DropManager.h \
    src/Items/Medical/MedicalItem.h \
    src/UI/UIManager.h

# 资源文件
RESOURCES += assets/assets.qrc
