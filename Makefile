CC = gcc
CFLAGS = -Wall -Wextra -IYEAR_DATA/Sommaire -IAGE_DATA/Sommaire -ICRASH_DATA/Sommaire

SRC = main.c \
      YEAR_DATA/Source/YD_stats.c YEAR_DATA/Source/YD_lecture_csv.c YEAR_DATA/Source/YD_menu_utilisateur.c \
      AGE_DATA/Source/AD_stats.c AGE_DATA/Source/AD_lecture_csv.c AGE_DATA/Source/AD_menu_utilisateur.c \
      CRASH_DATA/Source/CH_stats.c CRASH_DATA/Source/CH_lecture_csv.c CRASH_DATA/Source/CH_menu_utilisateur.c

OBJ = main.o \
      YEAR_DATA/Source/YD_stats.o YEAR_DATA/Source/YD_lecture_csv.o YEAR_DATA/Source/YD_menu_utilisateur.o \
      AGE_DATA/Source/AD_stats.o AGE_DATA/Source/AD_lecture_csv.o AGE_DATA/Source/AD_menu_utilisateur.o \
      CRASH_DATA/Source/CH_stats.o CRASH_DATA/Source/CH_lecture_csv.o CRASH_DATA/Source/CH_menu_utilisateur.o

all: crashTech

crashTech: $(OBJ)
	$(CC) $(OBJ) -o crashTech

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) crashTech crashTech.exe

re: clean all