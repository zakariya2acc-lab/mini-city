
BLOCKSDS ?= /opt/blocksds/core

NAME := mini_city

GAME_TITLE := MINI CITY
GAME_SUBTITLE := Nintendo DS Edition
GAME_AUTHOR := DDS
SOURCEDIRS := source

include $(BLOCKSDS)/sys/default_makefiles/rom_arm9/Makefile
