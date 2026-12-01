g++ -O1 -g -Wall -Wextra -pedantic -fsanitize=address,undefined \
    main.cpp \
    c/*.cpp \
    c/*/*.cpp \
    ../global_utils/*.cpp \
    -I h \
    -I ../global_utils \
    -L /opt/homebrew/lib \
    -lraylib \
    -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo \
    -o main
