QT += core gui widgets
INCLUDEPATH += $$PWD
CONFIG += c++17

SOURCES += \
    main.cpp \
    entities/Character.cpp \
    entities/Survivor.cpp \
    entities/PlayerSurvivor.cpp \
    entities/AISurvivor.cpp \
    entities/Hunter.cpp \
    entities/CipherMachine.cpp \
    entities/Gate.cpp \
    entities/Wall.cpp \
    entities/Grass.cpp \
    ai/AIDecisionMaker.cpp \
    ai/HunterBehavior.cpp \
    ai/SurvivorBehavior.cpp \
    GameScene.cpp \
    GameEngine.cpp

HEADERS += \
    GameConfig.h \
    entities/Character.h \
    entities/Survivor.h \
    entities/PlayerSurvivor.h \
    entities/AISurvivor.h \
    entities/Hunter.h \
    entities/CipherMachine.h \
    entities/Gate.h \
    entities/Wall.h \
    entities/Grass.h \
    ai/AIDecisionMaker.h \
    ai/HunterBehavior.h \
    ai/SurvivorBehavior.h \
    GameScene.h \
    GameEngine.h