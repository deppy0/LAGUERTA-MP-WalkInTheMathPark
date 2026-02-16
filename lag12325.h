#pragma once
#ifndef LAG12325_H
#define LAG12325_H
// Suspend CRT warnings (for Visual Studio)
#define _CRT_SECURE_NO_WARNINGS
#define _CRT_NONSTDC_NO_WARNINGS

// Seems like it is not defined in C99
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x04
#endif

// Standard I/O library for console I/O operations
// First to be included for utmost importance.
// The rest of the includes are alphabetical.
#include "stdio.h"
// Solely for getch()
#include "conio.h"
// Solely for tolower()
#include "ctype.h"
// Had to be included because of %lld issues with -Wformat.
// -Wformat wants me to use "%"PRId64 for printf and "%"SCNd64 for scanf
// instead of the straightforward "%lld" for long long int
#include "inttypes.h"
// Math library for mathematical concepts
#include "math.h"
// Solely for abort()
#include "stdlib.h"
// Time library for seeding
#include "time.h"
// Solely for Beep() and Sleep() functions
#include "Windows.h"

// 19 chars for MAXLONGLONG + 1 char for negative sign + 1 char for newline + 1 char for NUL
#define FGETS_MAXLENLLONG 22

// Bunch of spaces (default 30) that pushes the game board along the console screen.
#define BOARD_INDENT "                              "

// Game difficulty constants
#define DIFFICULTY_EASY 0xFAC1L // facil = easy
#define DIFFICULTY_NORMAL 0x2073AL // normal = normal
#define DIFFICULTY_HARD 0xD1F1C1L // dificil = hard

size_t pseudorandom(double *r);
int nrange(int idMin, int idMax, double *iolfSeed);
long long evaluate_expression1(unsigned uOperation, unsigned uNegLeft, unsigned uNegRight, long long lldLeft, long long lldRight);
void evaluate_expression2(unsigned iuOperations, size_t illuValues, long long *olldAnswer);
void evaluate_expression3(unsigned iuOperations, size_t illuValues, long long *olldAnswer);
void random_expression(unsigned iuDifficulty, double *iolfExpSeed, long long *olldAnswer);
void get_turn(
	unsigned iuDifficulty, unsigned iuTurn, unsigned iuTurnCount, // Input statuses
	unsigned *ouPlayersLeft, unsigned *ouWinner, unsigned *ouExtraTurn, // Output statuses
	int *odPlayer1, int *odPlayer2, int *odPlayer3, int *odPlayer4, // Player states
	int *odPlayerPos1, int *odPlayerPos2, int *odPlayerPos3, int *odPlayerPos4, // Player positions on the board
	int *iodKeyPress, int *odDieInfo, int *odPenaltyInfo, double *iolfCurrentSeed, double *iolfPenaltySeed, double *iolfExpSeed, // Generation
	long long *olldAnswer, long long *iolldPlayerPrompt // Expression solving
);
#endif
