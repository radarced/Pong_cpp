OBJS = src/game.cpp src/main.cpp src/LTexture.cpp src/Vector2.cpp src/Glider.cpp src/Ball.cpp src/EntityManager.cpp src/RenderManager.cpp src/LTextureManager.cpp src/ScoreManager.cpp src/InputManager.cpp

OBJ_NAME = Pong

COMPILER = g++

COMPILER_FLAGS = -std=c++17

LINKER_FLAGS = -lmingw32 -lSDL2main -lSDL2 -lSDL2_image

INCLUDE_PATHS = -IC:/libs/SDL2/include/SDL2

COMPILED_DEFS_PATH = -LC:/libs/SDL2/lib

all : $(OBJS)
	$(COMPILER) $(OBJS) $(INCLUDE_PATHS) $(COMPILED_DEFS_PATH) $(LINKER_FLAGS) $(COMPILER_FLAGS) -o $(OBJ_NAME)