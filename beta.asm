%include "assemblypp.inc"

BOOT16
COLOR 0x1, 0xF
AT 1, 0
PRINTLN "-----(MyOS)-----"

INPUT "Name: ", username
INPUT "Password: ", password

PRINTVAR username
NL
PRINTVAR password
NL

HALT

STR username, "                                "
STR password, "                                "

PADBOOT