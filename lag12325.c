/******************************HONESTY CLAUSE*********************************
	This is to certify that this project is my own work, based on my personal
	efforts in studying and applying the concepts learned. I have constructed
	the functions and their respective algorithms and corresponding code by
	myself. The program was run, tested, and debugged by my own efforts. I
	further certify that I have not copied in part or whole or otherwise
	plagiarized the work of other students and/or persons.
	
	LAGUERTA, KURT ANJO AZUCENA - 12412325 - S27A
******************************************************************************/
// Header file
#include "lag12325.h"

/*
 * Returns the symbol for the target operand.
 * @param uOperations - Operation set for lookup.
 * @param uOrdinal - Ordinal number corresponding to the nth operand.
 * @returns A char corresponding to the operand, i.e. +, -, *, /, or %.
 */
static char operator_char(unsigned uOperations, unsigned uOrdinal)
{
	if (uOrdinal == 0 || uOrdinal > 3) { puts("Number of operations must be between 1 and 3."); abort(); }
	switch ((uOperations >> 4 * (3 - uOrdinal)) & 0b1111)
	{
		default:
		case 1:
		case 6:
		case 11:
			return '+';
		case 2:
		case 7:
		case 12:
			return '-';
		case 3:
		case 8:
		case 13:
			return '*';
		case 4:
		case 9:
		case 14:
			return '\\';
		case 5:
		case 10:
		case 15:
			return '%';
	}
}

/*
 * Returns a code that signifies the order of computation during expression evaluation.
 * @param uOperations - Operation set to read.
 * @param uCount - Number of operands to take starting from the left.
 * @returns A binary code signifying the order of computation.
 */
static unsigned operator_set_type(unsigned uOperations, unsigned uCount)
{
	if (uCount == 0 || uCount > 3) { puts("Number of operations must be between 1 and 3."); abort(); }

	unsigned r = 0, i = 0;
	while (++i <= uCount)
	{
		unsigned o = (uOperations >> 4 * (3 - i)) & 0b1111;
		switch (o)
		{
			default:
			case 1:
			case 2:
			case 6:
			case 7:
			case 11:
			case 12:
				break;
			case 3:
			case 4:
			case 5:
			case 8:
			case 9:
			case 10:
			case 13:
			case 14:
			case 15:
				r += 1 << (3 - i);
				break;
		}
	}
	return r;
}

/*
 * Prints the expression contained by the given parameters.
 * @param uDifficulty - Game difficulty.
 * @param uExprType - Expression type. The order of computation to follow.
 * @param uOperations - Operation set to read.
 * @param lluValues - Values to read.
 */
static void print_expression(unsigned uDifficulty, unsigned uExprType, unsigned uOperations, size_t lluValues)
{
	// Composition of an operation set variable
	//     12   8    4     <- xth binary digit
	// 0 b 0000 0000 0000
	//      |    |    |
	//      op1 op2  op3
	//
	// Composition of a value set variable
	//       52 51 50 49               48   36   24   12   <- xth binary digit
	// ( 0 b 0  0  0  0  << 48 ) + 0 x 000  000  000  000
	//        vvvvvvvvvv                |    |    |    |
	//           signs                 num1 num2 num3 num4
	//        (1neg, 0pos)
	//
	//
	// Example:
	// Expression type: 3 operations
	// Operation set: 0 b 0010 0001 0100
	// Value set: 0 b 1 1 1 0 + 0 x 467 0D0 DD5 212
	// Operations: n1 - n2 + n3 / n4
	// n1 = 0x467 = 1127; sign = negative
	// n2 = 0x0D0 = 208 ; sign = negative
	// n3 = 0xDD5 = 3541; sign = negative
	// n4 = 0x212 = 530 ; sign = positive
	//
	// Resulting expression: -1127 - -208 + -3541 / 530 = ?
	// Answer: -925
	//
	// Test snippet of the above:
	// unsigned uOps = 0b001000010100;
	// size_t lluVals = ((size_t)0b1110 << 48) + 0x4670D0DD5212;
	// long long lldAns;
	// print_expression(DIFFICULTY_HARD, 3, uOps, lluVals);
	// evaluate_expression3(uOps, lluVals, &lldAns);
	// printf("%lld\n", lldAns); // prints -925
	// return 0;
	
	// Values
	long long n1, n2, n3, n4;
	// Signs
	unsigned s1, s2, s3, s4;
	// Operator characters
	char c1, c2, c3;

	n1 = (lluValues >> 36) & 0xFFF;
	n2 = (lluValues >> 24) & 0xFFF;
	n3 = (lluValues >> 12) & 0xFFF;
	n4 = (lluValues >> 00) & 0xFFF;

	s1 = (lluValues >> 51) & 0b1 && n1 != 0;
	s2 = (lluValues >> 50) & 0b1 && n2 != 0;
	s3 = (lluValues >> 49) & 0b1 && n3 != 0;
	s4 = (lluValues >> 48) & 0b1 && n4 != 0;

	c1 = operator_char(uOperations, 1);
	c2 = operator_char(uOperations, 2);
	c3 = operator_char(uOperations, 3);

	switch (uDifficulty)
	{
		case DIFFICULTY_EASY:
			printf(
				""BOARD_INDENT""
				"Question for Easy:\n"
			);
			break;
		case DIFFICULTY_NORMAL:
			printf(
				""BOARD_INDENT""
				"Question for Normal:\n"
			);
			break;
		case DIFFICULTY_HARD:
			printf(
				""BOARD_INDENT""
				"Question for Hard:\n"
			);
			break;
		default:
			puts("Invalid difficulty");
			abort();
	}
	switch (uExprType)
	{
		case 1:
			printf(
				""BOARD_INDENT""
				"%s%"PRId64" %c %s%"PRId64" = ? ",
				s1 ? "-" : "", n1, c1,
				s2 ? "-" : "", n2
			);
			break;
		case 2:
			printf(
				""BOARD_INDENT""
				"%s%"PRId64" %c %s%"PRId64" %c %s%"PRId64" = ? ",
				s1 ? "-" : "", n1, c1,
				s2 ? "-" : "", n2, c2,
				s3 ? "-" : "", n3
			);
			break;
		case 3:
			printf(
				""BOARD_INDENT""
				"%s%"PRId64" %c %s%"PRId64" %c %s%"PRId64" %c %s%"PRId64" = ? ",
				s1 ? "-" : "", n1, c1,
				s2 ? "-" : "", n2, c2,
				s3 ? "-" : "", n3, c3,
				s4 ? "-" : "", n4
			);
			break;
		default:
			puts("Invalid expression type");
			abort();
	}
}

/*
 * Shows the game board.
 * @param dPlayerPos1~4 - Tile number of the four players.
 * @param dPlayer1~4 - Current state of the four players, alive or eliminated on a specific turn.
 * @param uTurn - Ordinal number of the turn player.
 */
static void print_map(
	int dPlayerPos1, int dPlayerPos2, int dPlayerPos3, int dPlayerPos4,
	int dPlayer1, int dPlayer2, int dPlayer3, int dPlayer4, unsigned uTurn
)
{
	// Declarations
	int iterator = 50, len = 2,
		rank = 0, rank_parity = 0;
	// Map drawing
	printf(
		"\n"
		""BOARD_INDENT"" "======================================================"
		"\n"
		""BOARD_INDENT"" "||                                                  ||"
		"\n");
	while (iterator != 0)
	{
		printf(""BOARD_INDENT"");
		// This condition will tell the loop what rank it is iterating so that 
		// it would perform an iteration according to the rank parity, or whether
		// the rank is odd or even.
		// To ensure equal amount of numbers for each rank, 10 numbers per rank
		// would be the best approach.
		if (iterator % 10 == 0)
		{
			rank = iterator / 10;
			rank_parity = rank % 2;
		}
		// Rank parity of 1 indicates that we are iterating on an odd rank.
		// (Since n mod 2 = 1 and 2n mod 2 = 0.)
		if (rank_parity)
		{
			// Apply border style and indicate the direction of the numbers.
			printf("||  ->  ");
			// On odd ranks, there should be ten numbers of increasing order.
			// So when iterating rank 5, in which the iterator is 50, 10 should be
			// subtracted from the iterator and then print the numbers back up to 50.
			iterator -= 10;
			do
			{
				// Immediately increment the iterator so it would start printing at 41.
				iterator++;
				// The number is underlined and blinks repeatedly in blue when a player is standing there.
				if (iterator == dPlayerPos1 || iterator == dPlayerPos2 || iterator == dPlayerPos3 || iterator == dPlayerPos4)
					printf("\x1b[4;5;96m");
				// For the number where the turn player stands however, the color would instead be according
				// to the indicated color on the lower text.
				if (iterator == dPlayerPos1 && uTurn == 1)
					printf("\x1b[4;5;38;5;201m");
				else if (iterator == dPlayerPos2 && uTurn == 2)
					printf("\x1b[4;5;38;5;202m");
				else if (iterator == dPlayerPos3 && uTurn == 3)
					printf("\x1b[4;5;38;5;183m");
				else if (iterator == dPlayerPos4 && uTurn == 4)
					printf("\x1b[4;5;38;5;184m");
				else;
				// Write the current number.
				printf("%.*u\x1b[0m", len, iterator);
				// Rank 5 ends at 50, therefore finish the border and add a new line for the lower rank.
				// Otherwise, separate for the next number with two spaces.
				if (iterator == rank * 10)
					printf("      ||" "\n");
				else
					printf("  ");
			} while (iterator != rank * 10); // Stops looping at 50 as for our example
			// Since we worked our way up to 50, it means we got back to where we started.
			// We have to subtract 10 from the iterator again to have the condition 
			// indicate that rank 4 is the next one to iterate, since 50 - 10 = 40 
			// and rank = 40 / 10 = 4.
			iterator -= 10;
		}
		else
		{
			// Apply the border style.
			// The arrow would be on the right side, so the left side should be blank.
			printf("||      ");
			// On even ranks, there should be ten numbers of decreasing order.
			// We can iterate right away, no need to subtract anything unlike for the odd ranks.
			do
			{
				// If we were to iterate rank 4 for example, we start at 40, and we should
				// print our way down to 31.
				// The number formatting is provided the same way as above.
				if (iterator == dPlayerPos1 || iterator == dPlayerPos2 || iterator == dPlayerPos3 || iterator == dPlayerPos4)
					printf("\x1b[4;5;96m");
				if (iterator == dPlayerPos1 && uTurn == 1)
					printf("\x1b[4;5;38;5;201m");
				else if (iterator == dPlayerPos2 && uTurn == 2)
					printf("\x1b[4;5;38;5;202m");
				else if (iterator == dPlayerPos3 && uTurn == 3)
					printf("\x1b[4;5;38;5;183m");
				else if (iterator == dPlayerPos4 && uTurn == 4)
					printf("\x1b[4;5;38;5;184m");
				else;
				// Write the current number.
				printf("%.*u\x1b[0m", len, iterator);
				// Indicate the direction, finish the border, and add new line for
				// the next lower rank once we reach 31 (4 * 10 - 9 = 31).
				// Otherwise just separate for the next number with two spaces.
				if (iterator == rank * 10 - 9)
					printf("  <-  ||" "\n");
				else
					printf("  ");
			} while (iterator-- != rank * 10 - 9); // Stops looping at 31 as for our example
			// We have to subtract 1 at the end so that we can iterate the next lower rank,
			// since rank = (31 - 1) / 10 = 30 / 10 = 3.
			// However, we can see that 'iterator--' inside the while clause already got that covered.
		}
		printf(""BOARD_INDENT"" "||                                                  ||" "\n");
		// After this loop, the board should then look like this, if iterator = 50:
		//        ======================================================
		//        ||                                                  ||
		//        ||  ->  41  42  43  44  45  46  47  48  49  50      ||
		//        ||                                                  ||
		//        ||      40  39  38  37  36  35  34  33  32  31  <-  ||
		//        ||                                                  ||
		//        ||  ->  21  22  23  24  25  26  27  28  29  30      ||
		//        ||                                                  ||
		//        ||      20  19  18  17  16  15  14  13  12  11  <-  ||
		//        ||                                                  ||
		//        ||  ->  01  02  03  04  05  06  07  08  09  10      ||
		//        ||                                                  ||
		//        ======================================================
		// This loop is also dynamic **as long as the starting point is divisible by 10.**
		// Simply change the value of 'iterator' to what is desired as well as the value of 
		// 'len' accordingly to how many digits 'iterator' would have, e.g. 1000 has 4 digits,
		// then 'len' would be 4.
	}
	// Close the bottom border.
	printf(""BOARD_INDENT"" "======================================================" "\n");
	// In case of overlaps, show player info, i.e. what number they are standing on.
	printf(
		"\n"
		""BOARD_INDENT""
		"    %s%sP1: %s%.*d%s   "
		"    %s%sP2: %s%.*d%s   "
		"    %s%sP3: %s%.*d%s   "
		"    %s%sP4: %s%.*d%s   "
		"\n",

		uTurn == 1 ? "\x1b[48;5;18m" : "", // Highlights text during turn
		dPlayer1 != 1 ? "\x1b[40;30m" : "\x1b[38;5;201m", // Player color
		dPlayer1 != 1 ? "\x1b[40;30m" : "\x1b[93m", len, dPlayerPos1, "\x1b[0m", // Position color

		uTurn == 2 ? "\x1b[48;5;18m" : "",
		dPlayer2 != 1 ? "\x1b[40;30m" : "\x1b[38;5;202m",
		dPlayer2 != 1 ? "\x1b[40;30m" : "\x1b[93m", len, dPlayerPos2, "\x1b[0m",

		uTurn == 3 ? "\x1b[48;5;18m" : "",
		dPlayer3 != 1 ? "\x1b[40;30m" : "\x1b[38;5;183m",
		dPlayer3 != 1 ? "\x1b[40;30m" : "\x1b[93m", len, dPlayerPos3, "\x1b[0m",

		uTurn == 4 ? "\x1b[48;5;18m" : "",
		dPlayer4 != 1 ? "\x1b[40;30m" : "\x1b[38;5;184m",
		dPlayer4 != 1 ? "\x1b[40;30m" : "\x1b[93m", len, dPlayerPos4, "\x1b[0m"
	);
}

/*
 * Updates the status bar.
 * @param uTurn - Ordinal number of the turn player.
 * @param uTurnCount - Total turns passed since the start of the game.
 * @param uDifficulty - Game difficulty.
 * @param uPlayersLeft - Indicates how many players are left.
 * @param lfCurrentSeed - Seed used for the die roll.
 * @param dDieInfo - Die roll result.
 * @param cKeyPress - Key pressed for seeding the die roll.
 */
static void status_update(unsigned uTurn, unsigned uTurnCount, unsigned uDifficulty, unsigned uPlayersLeft, double lfCurrentSeed, int dDieInfo, char cKeyPress)
{
	printf(
		""BOARD_INDENT""
		"\x1b[97mP%d  "
		"%s  "
		"\x1b[97m%u \x1b[0mleft  "
		"\x1b[97mSeed: \x1b[93m%lf  "
		"\x1b[97mRoll: \x1b[93m%u  "
		"\x1b[97mKey: \x1b[94m%c  "
		"\x1b[97mT#%u\x1b[0m"
		"\n",
		uTurn,
		uDifficulty == DIFFICULTY_EASY ? "\x1b[92mEASY" :
		uDifficulty == DIFFICULTY_NORMAL ? "\x1b[94mNORMAL" :
		uDifficulty == DIFFICULTY_HARD ? "\x1b[91mHARD" :
		"This portion of the code is unreachable.",
		uPlayersLeft, lfCurrentSeed, dDieInfo, cKeyPress, uTurnCount
	);
}

/*
 * Generates a pseudorandom number of up to 16-digits.
 * @param r - I/O. Seed for generation, between -/+ 1E275. Replaced with a new one after generation.
 * @returns A number of up to 16-digits in length.
 */
size_t pseudorandom(double *r)
{
	// Needs to be limited to 1E275 because the value would be multiplied to time(NULL)
	// and time(NULL) usually holds 8 digits in length, and could get even bigger as
	// time passes and course further towards INT_MAX.
	// 
	// A double's limit is 1.7E308, so for safety measures we limit the power to 275.
	// 275 + 10 for time(NULL) + 3 for looping operations = 288.
	// 
	// In case time(NULL) is changed to size_t, there would still be room.
	// 275 + 21 for time(NULL) + 3 for looping operations = 299.
	if (*r < -1E275 || *r > +1E275) { puts("Exceeds limit"); abort(); }
	// Declarations
	size_t c, t, s;
	double d;
	int iterator, last;
	// Create an "initial remnant" (r1) from the first seed (r0) and the current time constant (T).
	// r1 = 2 . log(T . |r0 + 1|)
	// This results into a 2-3-digit integral part with an irrational fractional part.
	*r = log(fabs(1.0 + *r) * time(NULL)) * 2.0;
	// The accumulating ticks elapsed (t) since start of the loop will serve as the third seed.
	c = (size_t)clock();
	t = 0;
	iterator = 0;
	do
	{
		// Although not guaranteed, the goal of this function is to avoid all observable patterns caused
		// by the time constant (T). This pattern is evident up to the first eight digits of the initial
		// remnant counting from the leftmost digit of the integral part up to the digits across the decimal place.

		// To completely get rid of these digits, the decimal point of the initial remnant should be shifted 8 - 3 = 5 
		// places to the right.
		// 
		*r *= 1.0E5;
		// Then, we take the float modulo 1 of the initial remnant to drop the integral part, leaving us with the irrational part.
		// Finally, we get the first 16 digits of the irrational part by shifting 16 decimal places to the right, and casting to
		// size_t to get rid of the fractional part.
		s = (size_t)(fmod(*r, 1.0) * 1.0E16);

		// Now, we have to create a new remnant for the next iterations.
		// Start getting the discriminant (d) by subtracting the seed to the old remnant, 
		// rounding it down, and then getting its absolute value.
		d = fabs(floor(*r - (double)(s)));

		// Accumulate the ticks
		t += clock() - c;

		// We use the discriminant and the accumulating ticks to obtain a new remnant (rn) as follows:
		// rn = log_r1(T . d + t) * 8^[fp(s / 10^6)]
		// Note that fp(x) represents the fractional part of x, where x E R, in this case "s / 10^6".
		*r = log(time(NULL) * d + t) / log(*r) * pow(8.0, fmod(s / 1E6, 1.0));

		// The number of times this loop would repeat is dependent on the new remnant.
		// The number of iterations is determined by taking three digits from the fractional part as a whole number.
		// However, since the minimum is 2 iterations, we have to add 2.
		if (iterator == 0)
			last = 2 + (int)(fmod(*r, 1.0) * 1000.0);

		// Six seeds used in all:
		// - User's remnant (r0)
		// - Initial remnant (r1)
		// - Time constant (T)
		// - Accumulating ticks (t)
		// - Discriminant (d)
		// - New remnant (rn)
	} while (++iterator < last);
	return s;
}

/*
 * Generates a pseudorandom number within the specified range.
 * @param idMin - Input. Minimum number to generate.
 * @param idMax - Input. Maximum number to generate.
 * @param iolfSeed - I/O. Seed to use for generation. Replaced with a new one after generation.
 * @returns A number within the inclusive range.
 */
int nrange(int idMin, int idMax, double *iolfSeed)
{
	if (idMin > idMax) { fprintf(stderr, "Lower bound must be at most the upper bound."); abort(); }
	return (int)(pseudorandom(iolfSeed) % (size_t)(idMax - idMin + 1)) + idMin;
}

/*
 * Evaluates a solo expression containing 1 operand.
 * @param uOperation - Operation to use.
 * @param uNegLeft - Boolean. Tells if the left value is negative.
 * @param uNegRight - Boolean. Tells if the right value is negative.
 * @param lldLeft - Left value.
 * @param lldRight - Right value.
 * @returns The answer to the given expression.
 */
long long evaluate_expression1(unsigned uOperation, unsigned uNegLeft, unsigned uNegRight, long long lldLeft, long long lldRight)
{
	long long
		left = lldLeft * (uNegLeft ? -1 : 1),
		right = lldRight * (uNegRight ? -1 : 1);
	// Apply the corresponding operand between the left and right values
	switch (uOperation)
	{
		default:
		case 0:
		case 1:
		case 6:
		case 11:
			return left + right;
		case 2:
		case 7:
		case 12:
			return left - right;
		case 3:
		case 8:
		case 13:
			return left * right;
		case 4:
		case 9:
		case 14:
			return left / right;
		case 5:
		case 10:
		case 15:
			return left % right;
	}
}

/*
 * Evaluates a dual expression containing 2 operands.
 * @param iuOperations - Input. Operation set to use.
 * @param illuValues - Input. Values to use.
 * @param olldAnswer - Output. Container for the answer to the expression.
 */
void evaluate_expression2(unsigned iuOperations, size_t illuValues, long long *olldAnswer)
{
	// Identify the ordering
	unsigned ost = operator_set_type(iuOperations, 2);
	// Temporary containers
	long long a1;
	switch (ost)
	{
		// Compute from left to right
		default:
		case 0b110:
		case 0b100:
		case 0b000:
		{
			a1 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 1)) & 0b1111,
				(illuValues >> 51) & 0b1,
				(illuValues >> 50) & 0b1,
				(illuValues >> 36) & 0xFFF,
				(illuValues >> 24) & 0xFFF
			);
			*olldAnswer = evaluate_expression1(
				(iuOperations >> 4 * (3 - 2)) & 0b1111,
				0,
				(illuValues >> 49) & 0b1,
				a1,
				(illuValues >> 12) & 0xFFF
			);
			break;
		}
		// Compute the right first, and then compute from left to right
		case 0b010:
		{
			a1 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 2)) & 0b1111,
				(illuValues >> 50) & 0b1,
				(illuValues >> 49) & 0b1,
				(illuValues >> 24) & 0xFFF,
				(illuValues >> 12) & 0xFFF
			);
			*olldAnswer = evaluate_expression1(
				(iuOperations >> 4 * (3 - 1)) & 0b1111,
				(illuValues >> 51) & 0b1,
				0,
				(illuValues >> 36) & 0xFFF,
				a1
			);
			break;
		}
	}
}

/*
 * Evaluates a triple expression containing 3 operands.
 * @param iuOperations - Input. Operation set to use.
 * @param illuValues - Input. Values to use.
 * @param olldAnswer - Output. Container for the answer to the expression.
 */
void evaluate_expression3(unsigned iuOperations, size_t illuValues, long long *olldAnswer)
{
	// Identify the ordering
	unsigned ost = operator_set_type(iuOperations, 3);
	// Temporary containers
	long long a1, a2;
	switch (ost)
	{
		// Compute from left to right
		default:
		case 0b111:
		case 0b110:
		case 0b100:
		case 0b000:
		{
			a1 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 1)) & 0b1111,
				(illuValues >> 51) & 0b1,
				(illuValues >> 50) & 0b1,
				(illuValues >> 36) & 0xFFF,
				(illuValues >> 24) & 0xFFF
			);
			a2 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 2)) & 0b1111,
				0,
				(illuValues >> 49) & 0b1,
				a1,
				(illuValues >> 12) & 0xFFF
			);
			*olldAnswer = evaluate_expression1(
				(iuOperations >> 4 * (3 - 3)) & 0b1111,
				0,
				(illuValues >> 48) & 0b1,
				a2,
				illuValues & 0xFFF
			);
			break;
		}
		// Compute middle first, and then compute from left to right
		case 0b010:
		{
			a1 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 2)) & 0b1111,
				(illuValues >> 50) & 0b1,
				(illuValues >> 49) & 0b1,
				(illuValues >> 24) & 0xFFF,
				(illuValues >> 12) & 0xFFF
			);
			a2 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 1)) & 0b1111,
				(illuValues >> 51) & 0b1,
				0,
				(illuValues >> 36) & 0xFFF,
				a1
			);
			*olldAnswer = evaluate_expression1(
				(iuOperations >> 4 * (3 - 3)) & 0b1111,
				0,
				(illuValues >> 48) & 0b1,
				a2,
				illuValues & 0xFFF
			);
			break;
		}
		// Compute answer from mid to right, and then compute from left to right
		case 0b011:
		{
			a1 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 2)) & 0b1111,
				(illuValues >> 50) & 0b1,
				(illuValues >> 49) & 0b1,
				(illuValues >> 24) & 0xFFF,
				(illuValues >> 12) & 0xFFF
			);
			a2 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 3)) & 0b1111,
				0,
				(illuValues >> 48) & 0b1,
				a1,
				illuValues & 0xFFF
			);
			*olldAnswer = evaluate_expression1(
				(iuOperations >> 4 * (3 - 1)) & 0b1111,
				(illuValues >> 51) & 0b1,
				0,
				(illuValues >> 36) & 0xFFF,
				a2
			);
			break;
		}
		// Compute the rightmost operand, then compute from left to right
		case 0b001:
		case 0b101:
		{
			a1 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 3)) & 0b1111,
				(illuValues >> 49) & 0b1,
				(illuValues >> 48) & 0b1,
				(illuValues >> 12) & 0xFFF,
				illuValues & 0xFFF
			);
			a2 = evaluate_expression1(
				(iuOperations >> 4 * (3 - 1)) & 0b1111,
				(illuValues >> 51) & 0b1,
				(illuValues >> 50) & 0b1,
				(illuValues >> 36) & 0xFFF,
				(illuValues >> 24) & 0xFFF
			);
			*olldAnswer = evaluate_expression1((iuOperations >> 4 * (3 - 2)) & 0b1111, 0, 0, a2, a1);
			break;
		}
	}
}

/*
 * Gives a random expression based on the difficulty.
 * @param iuDifficulty - Input. Game difficulty.
 * @param olldAnswer - Output. Answer for the given random expression.
 */
void random_expression(unsigned iuDifficulty, double *iolfExpSeed, long long *olldAnswer)
{
	// Declarations
	double seed, temp_seed = *iolfExpSeed;
	unsigned uOperations, uExprType;
	size_t lluValues, r1, r2;
	int lim, signs, chance,
		o1, o2, o3,
		n1, n2, n3, n4;
	// Set preliminary seed
	r1 = pseudorandom(&temp_seed);
	temp_seed += r1 / 1E14;
	r2 = pseudorandom(&temp_seed);
	seed = log(time(NULL) * 122105.12412325 * r1) / log(3 * *iolfExpSeed * r2);
	// Randomize operations
	o1 = nrange(0b0001, 0b1111, &seed);
	o2 = nrange(0b0001, 0b1111, &seed);
	o3 = nrange(0b0001, 0b1111, &seed);
	uOperations = (o1 << 8) + (o2 << 4) + (o3 << 0);
	// Randomize signs
	signs = nrange(0b0000, 0b1111, &seed);
	// Set limit depending on difficulty
	switch (iuDifficulty)
	{
		case DIFFICULTY_EASY:
			lim = 10;
			break;
		case DIFFICULTY_NORMAL:
			lim = 100;
			break;
		case DIFFICULTY_HARD:
			lim = 1000;
			break;
		default:
			puts("Invalid difficulty");
			abort();
	}
	// Randomize values depending on limit
	n1 = nrange(0, lim, &seed);
	// No zeros on the right side of / and % so we have to
	// conditionalize that with switch blocks to remove 0
	// from the pseudorandom range.
	switch (o1)
	{
		default:
			n2 = nrange(0, lim, &seed);
			break;
		case 4:
		case 9:
		case 14:
			n2 = nrange(1, lim, &seed);
			break;
		case 5:
		case 10:
		case 15:
			n2 = nrange(1, lim, &seed);
			signs = ((signs << 3) & 1) + ((signs << 1) & 1) + ((signs << 0) & 1);
			break;
	}
	switch (o2)
	{
		default:
			n3 = nrange(0, lim, &seed);
			break;
		case 4:
		case 9:
		case 14:
			n3 = nrange(1, lim, &seed);
			break;
		case 5:
		case 10:
		case 15:
			n3 = nrange(1, lim, &seed);
			signs = ((signs << 3) & 1) + ((signs << 2) & 1) + ((signs << 0) & 1);
			break;
	}
	switch (o3)
	{
		default:
			n4 = nrange(0, lim, &seed);
			break;
		case 4:
		case 9:
		case 14:
			n4 = nrange(1, lim, &seed);
			break;
		case 5:
		case 10:
		case 15:
			n4 = nrange(1, lim, &seed);
			signs = ((signs << 3) & 1) + ((signs << 2) & 1) + ((signs << 1) & 1);
			break;
	}
	lluValues =
		((size_t)signs << 48) +
		((size_t)n1 << 36) + ((size_t)n2 << 24) +
		((size_t)n3 << 12) + ((size_t)n4 << 00);
	// Give expression depending on difficulty
	// Easy mode: 60% chance for simple expression,
	//            40% chance for double expression
	// Normal mode: 35% chance for simple expression,
	//              50% chance for double expression,
	//              15% chance for triple expression
	// Hard mode: 40% chance for double expression,
	//            60% chance for triple expression
	chance = nrange(1, 100, &seed);
	uExprType = -1;
	switch (iuDifficulty)
	{
		case DIFFICULTY_EASY:
			if (chance <= 60)
			{
				uExprType = 1;
				*olldAnswer = evaluate_expression1(
					(uOperations >> 8) & 0b1111,
					(lluValues >> 51) & 1,
					(lluValues >> 50) & 1,
					(lluValues >> 36) & 0xFFF,
					(lluValues >> 24) & 0xFFF
				);
			}
			else
			{
				uExprType = 2;
				evaluate_expression2(
					uOperations,
					lluValues,
					olldAnswer
				);
			}
			break;
		case DIFFICULTY_NORMAL:
			if (chance <= 35)
			{
				uExprType = 1;
				*olldAnswer = evaluate_expression1(
					(uOperations >> 8) & 0b1111,
					(lluValues >> 51) & 1,
					(lluValues >> 50) & 1,
					(lluValues >> 36) & 0xFFF,
					(lluValues >> 24) & 0xFFF
				);
			}
			else if (chance <= 85)
			{
				uExprType = 2;
				evaluate_expression2(
					uOperations,
					lluValues,
					olldAnswer
				);
			}
			else
			{
				uExprType = 3;
				evaluate_expression3(
					uOperations,
					lluValues,
					olldAnswer
				);
			}
			break;
		case DIFFICULTY_HARD:
			if (chance <= 40)
			{
				uExprType = 2;
				evaluate_expression2(
					uOperations,
					lluValues,
					olldAnswer
				);
			}
			else
			{
				uExprType = 3;
				evaluate_expression3(
					uOperations,
					lluValues,
					olldAnswer
				);
			}
			break;
		default:
			puts("Invalid difficulty");
			abort();
	}
	print_expression(iuDifficulty, uExprType, uOperations, lluValues);
}

/*
 * Processes the player's turn.
 * @param iuDifficulty - Input. Game difficulty.
 * @param iuTurn - Input. Ordinal number of the turn player.
 * @param iuTurnCount - Input. Total turns passed since the start of the game.
 * @param ouPlayersLeft - Output. Indicates how many players are left.
 * @param ouWinner - Output. The winner of the game.
 * @param ouExtraTurn - Output boolean. Indicates if the turn player holds an extra turn.
 * @param odPlayer1~4 - Output. Current state of the four players, alive or eliminated on a specific turn.
 * @param odPlayerPos1~4 - Output. Tile number of the four players.
 * @param iodKeyPress - I/O. The most previous key that the player has pressed.
 * @param odDieInfo - Output. The result of the die roll.
 * @param odPenaltyInfo - Output. The result of the penalty corresponding to the die roll.
 * @param iolfCurrentSeed - I/O. The seed to be used for the die roll.
 * @param iolfPenaltySeed - I/O. The seed to be used for the penalty.
 * @param iolfExpSeed - I/O. The seed to be used for randomizing expressions.
 * @param olldAnswer - Output. The answer to the challenge expression given to the turn player.
 * @param iolldPlayerPrompt - I/O. The turn player's answer to the given challenge.
 */
void get_turn(
	unsigned iuDifficulty, unsigned iuTurn, unsigned iuTurnCount, 
	unsigned *ouPlayersLeft, unsigned *ouWinner, unsigned *ouExtraTurn,
	int *odPlayer1, int *odPlayer2, int *odPlayer3, int *odPlayer4,
	int *odPlayerPos1, int *odPlayerPos2, int *odPlayerPos3, int *odPlayerPos4,
	int *iodKeyPress, int *odDieInfo, int *odPenaltyInfo, double *iolfCurrentSeed, double *iolfPenaltySeed, double *iolfExpSeed,
	long long *olldAnswer, long long *iolldPlayerPrompt
)
{
	// 0. Declarations
	int iterator = 0; // Iterator for board animations
	unsigned uExceed = FALSE; // Toggled to TRUE if steps exceed 50
	int *ouTurnPlayerPos = NULL; // Pointer to position of turn player
	int *ouTurnPlayer = NULL; // Pointer to state of turn player

	// 1. Identify the position and state of the turn player
	switch (iuTurn)
	{
		case 1:
			ouTurnPlayerPos = odPlayerPos1;
			ouTurnPlayer = odPlayer1;
			break;
		case 2:
			ouTurnPlayerPos = odPlayerPos2;
			ouTurnPlayer = odPlayer2;
			break;
		case 3:
			ouTurnPlayerPos = odPlayerPos3;
			ouTurnPlayer = odPlayer3;
			break;
		case 4:
			ouTurnPlayerPos = odPlayerPos4;
			ouTurnPlayer = odPlayer4;
			break;
		default:
			fprintf(stderr, "%d", __LINE__);
			abort();
	}

	// Clear screen
	printf("\x1b[2J\x1b[3J\x1b[H");
	// Hide cursor
	printf("\x1b[?25l");

	// 2. Show game board
	print_map(
		*odPlayerPos1, *odPlayerPos2, *odPlayerPos3, *odPlayerPos4,
		*odPlayer1, *odPlayer2, *odPlayer3, *odPlayer4, iuTurn
	);
	printf("\n");

	// 3. Prompt a die roll
	printf(
		""BOARD_INDENT""
		"The difficulty is set on %s." "\n"
		""BOARD_INDENT""
		"Turn \x1b[97m#%u\x1b[0m belongs to \x1b[97mP%u\x1b[0m, and there %s \x1b[97m%u\x1b[0m player%s left." "\n\n"
		""BOARD_INDENT""
		"Press a key to roll a die... \x1b[94m\x1b[s" "\n"
		""BOARD_INDENT""
		"\x1b[93mPick your key wisely!" "\n"
		""BOARD_INDENT""
		"It will contribute to the randomness of your roll.\x1b[0m" "\x1b[u",
		iuDifficulty == DIFFICULTY_EASY ? "\x1b[92mEasy\x1b[0m" :
		iuDifficulty == DIFFICULTY_NORMAL ? "\x1b[94mNormal\x1b[0m" :
		iuDifficulty == DIFFICULTY_HARD ? "\x1b[91mHard\x1b[0m" :
		"This portion of the code is unreachable.",
		iuTurnCount, iuTurn, *ouPlayersLeft > 1 || *ouPlayersLeft == 0 ? "are" : "is", *ouPlayersLeft, *ouPlayersLeft > 1 ? "s" : ""
	);
	
	// Show cursor
	printf("\x1b[?25h");
	// Show pressed key
	*iodKeyPress = getch();
	// In case player pressed a non-character key, i.e. function key or control key,
	// which would be a key pair, add the values together by calling getch() again to get the second key.
	if (*iodKeyPress != '\r' && *iodKeyPress != '\n' &&
		(*iodKeyPress < 0x21 || *iodKeyPress > 0x7E))
	{
		int extension_key = *iodKeyPress;
		*iodKeyPress = getch();
		printf("<%d + %d>", extension_key, *iodKeyPress);
		*iodKeyPress += extension_key;
	}
	else
		printf("%c", *iodKeyPress);
	// Hide back cursor and return to latest line
	printf("\x1b[?25l\x1b[0m\n\n");

	// 4. Roll the die
	// Prepare the seed
	double lfSeedUsed;
	if (iuTurnCount != 1)
		lfSeedUsed = *iolfCurrentSeed += log(1.0 * iuTurnCount * *iolfExpSeed + (size_t)(*iodKeyPress) * time(NULL)) / log(2.0 * *iolfExpSeed);
	else
	{
		double temp_rnd = (size_t)(*iodKeyPress) * time(NULL);
		size_t r1 = pseudorandom(&temp_rnd), r2 = pseudorandom(&temp_rnd);
		lfSeedUsed = *iolfCurrentSeed = 
			log((double)time(NULL) + pow(*iodKeyPress, 2) * r1) / log(time(NULL) % 200 + *iodKeyPress + pow(r2 % 200, 2)) * 5;
	}
	printf(
		"\n"
		""BOARD_INDENT""
		"Rolling a die with a seed of \x1b[93m%lf\x1b[0m...",
		*iolfCurrentSeed
	);
	Sleep(1000);
	Beep(600, 1000);
	// Roll die
	*odDieInfo = nrange(1, 6, iolfCurrentSeed);
	Beep(1200, 1000);
	printf(
		"\n\n"
		""BOARD_INDENT""
		"\x1b[95mRoll finished.\x1b[0m" "\n\x1b[?25h"
		""BOARD_INDENT""
	);
	Beep(2000, 400);
	// Press any key to continue . . .
	system("pause");
	// Hide cursor
	printf("\x1b[?25l");

	// Clear all lines below the board (10 lines)
	for (int i = 0; i < 10; i++)
		printf("\n\x1b[2F\x1b[2K");

	// 5. Show die result
	status_update(iuTurn, iuTurnCount, iuDifficulty, *ouPlayersLeft, lfSeedUsed, *odDieInfo, *iodKeyPress);
	printf(
		"\n"
		""BOARD_INDENT""
		"\x1b[97mYour die resulted in a roll of \x1b[93m%u\x1b[0m." "\n"
		"\x1b[s",
		*odDieInfo
	);
	Sleep(2000);

	// 6. Update the board accordingly to the player's roll.
	iterator = 0;
	// Board step animation
	while (++iterator <= *odDieInfo)
	{
		printf("\x1b[H");
		// Go backwards if about to exceed tile 50
		if (uExceed)
			(*ouTurnPlayerPos)--;
		// Otherwise continue forward as usual
		else
			(*ouTurnPlayerPos)++;
		// Update map for each step to show the animation happening
		print_map(
			*odPlayerPos1, *odPlayerPos2, *odPlayerPos3, *odPlayerPos4,
			*odPlayer1, *odPlayer2, *odPlayer3, *odPlayer4, iuTurn
		);
		// If the player would exceed 50 in the middle of their steps,
		// show a message that they are going to start moving backwards from there
		if (*ouTurnPlayerPos == 50 && *odDieInfo != iterator)
		{
			Beep(325, 1000);
			Beep(325, 1000);
			uExceed = TRUE;
			printf(
				"\x1b[u"
				""BOARD_INDENT""
				"\x1b[93mLooks like you've reached 50!\x1b[0m" "\n"
				""BOARD_INDENT""
				"\x1b[38;5;159mHowever you're still stepping, so you need to step backwards...\x1b[0m" "\n"
				"\x1b[s"
			);
			Sleep(2000);
		}
		// Beep during each step
		if (iterator + 1 <= *odDieInfo)
		{
			Beep(500, 200);
			Sleep(175);
		}
	}
	Beep(1400, 250);
	Beep(1400, 250);
	Beep(1400, 250);

	// 7. Expression solving part
	// 7.1. Give penalty steps at random in case the player gets it wrong
	*odPenaltyInfo = nrange(1, 3, iolfPenaltySeed);
	printf(
		"\x1b[u"
		""BOARD_INDENT""
		"\x1b[93mYou must solve a math expression to stay on your ground.\x1b[0m" "\n"
		""BOARD_INDENT""
		"\x1b[91mOtherwise, you will have to move back \x1b[97m%u\x1b[0m \x1b[91mstep%s%s\x1b[0m",
		*odPenaltyInfo, *odPenaltyInfo > 1 ? "s" : "", uExceed ? " further!" : "."
	);
	Sleep(1500);
	// 7.2. Prompt for key press to proceed to the given expression
	printf("\x1b[?25h");
	printf(
		"\n\n"
		""BOARD_INDENT""
		"\x1b[107;30m[Press any key to unveil the expression!]\x1b[0m"
	);
	*iodKeyPress = getch();

	// Clear all lines below the board excluding the status bar (7 lines)
	printf("\n");
	for (unsigned i = 0; i < 5 + 2 * uExceed; i++)
		printf("\n\x1b[2F\x1b[2K");

	// Show math expression
	*iolfExpSeed = *iolfCurrentSeed * *iolfPenaltySeed;
	random_expression(iuDifficulty, iolfExpSeed, olldAnswer);
	// Save cursor position
	printf("\x1b[s");
	// Inform about the penalty
	printf(
		"\n"
		""BOARD_INDENT""
		"\x1b[91mA wrong answer results in a penalty of \x1b[97m%d \x1b[91mstep%s.",
		*odPenaltyInfo, *odPenaltyInfo > 1 ? "s" : ""
	);
	// Inform about the extra turn if 6 is rolled
	if (*odDieInfo == 6)
		printf(
			"\n"
			""BOARD_INDENT""
			"\x1b[92mMeanwhile, since you rolled a 6 this turn," "\n"
			""BOARD_INDENT""
			"you'll have an extra turn after you answer this!\x1b[0m"
			"\x1b[u"
		);
	else
		// No further messages aside from penalty
		printf("\x1b[u"); 
	
	// 7.3. Prompt for a numeric answer
	// Create a character array for the player's prompt,
	// enough to store even the highest value for long long.
	char prompt[FGETS_MAXLENLLONG] = { 0 };
	// Loop until input is valid
	while (prompt[0] == '\0')
	{
		// Keeps the cursor at the answer field while prompting
		// Also clears the answer field when input is invalid
		printf("\x1b[u\x1b[0K");
		// Get user input using fgets()
		fgets(prompt, sizeof(prompt), stdin);
		if (strlen(prompt) != 0)
		{
			// Remove '\n' at the end
			prompt[strlen(prompt) - 1] = '\0';
			// Iterate to check if prompt is numeric
			// If character is not a - or + at the beginning, or not a numeric digit anywhere in the prompt,
			// then invalidate the prompt by changing the first character into a NUL.
			// In the case that the user would type only '-' or only '+', it is considered zero.
			for (int i = 0; i < strlen(prompt); i++)
				if ((i == 0 && !isdigit(prompt[0]) && prompt[0] != '+' && prompt[0] != '-') ||
					(i != 0 && !isdigit(prompt[i])))
					prompt[0] = '\0';
		}
	}
	// Once input is valid, convert prompt to long long
	*iolldPlayerPrompt = atoll(prompt);
	// Hide cursor since input is finished at this point
	printf("\x1b[?25l");

	// 7.4. Check if answer is correct
	if (*olldAnswer == *iolldPlayerPrompt) // Correct answer
	{	
		// Highlight answer in green and beep
		printf("\x1b[u\x1b[0K\x1b[48;5;154;30m%"PRId64"\x1b[0m", *iolldPlayerPrompt);
		Beep(2000, 1000);
		// Congratulatory message
		// To prevent the messages from overlapping, clear the messages below the expression. (6 lines)
		// Save the current line beforehand so we can return.
		printf("\x1b[s");
		for (int i = 0; i < 6; i++)
			printf("\x1b[1E\x1b[2K");
		printf(
			"\x1b[u\n"
			""BOARD_INDENT""
			"\x1b[38;5;154mWell done, that is the correct answer!\x1b[0m" "\n"
			""BOARD_INDENT""
			"\x1b[38;5;51mYou get to retain your steps!\x1b[0m" "\n"
		);
		Sleep(1000);
		Beep(2500, 250);
	}
	else // Incorrect answer
	{
		*ouExtraTurn = FALSE;
		// Highlight answer in red and beep
		printf("\x1b[u\x1b[0K\x1b[101;30m%"PRId64"\x1b[0m", *iolldPlayerPrompt);
		Beep(400, 2000);
		// Unfortunate message
		// Same way as the congratulatory message, prevent message overlap
		printf("\x1b[s");
		for (int i = 0; i < 6; i++)
			printf("\x1b[1E\x1b[2K");
		printf(
			"\x1b[u\n"
			""BOARD_INDENT""
			"\x1b[91mNot quite. The correct answer is \x1b[97m%"PRId64"\x1b[91m." "\n",
			*olldAnswer
		);
		Sleep(750);
		printf(
			""BOARD_INDENT""
			"You gotta' pay up \x1b[97m%d \x1b[91mstep%s.\x1b[0m" "\n"
			""BOARD_INDENT"",
			*odPenaltyInfo, *odPenaltyInfo > 1 ? "s" : ""
		);
		Sleep(750);

		// Move back turn player because the answer is wrong
		iterator = 0;
		// Update map through iteration for a move-back animation
		printf("\x1b[s");
		while (iterator++ != *odPenaltyInfo && *ouTurnPlayerPos >= 0)
		{
			printf("\x1b[H");
			(*ouTurnPlayerPos)--;
			Beep(400, 200);
			print_map(
				*odPlayerPos1, *odPlayerPos2, *odPlayerPos3, *odPlayerPos4,
				*odPlayer1, *odPlayer2, *odPlayer3, *odPlayer4, iuTurn
			);
			Sleep(250);
		}
		printf("\x1b[u");
	}
	// 7.5. Grant the player an extra turn if they rolled a 6.
	//      Otherwise, simply proceed.
	// ** This condition only triggers when the player is still in game.
	if (*ouTurnPlayerPos >= 0 && *ouTurnPlayerPos < 50)
	{
		if (*odDieInfo == 6)
		{
			Sleep(1500);
			Beep(1000, 400);
			Beep(1200, 400);
			Beep(1600, 800);
			*ouExtraTurn = TRUE;
			printf(
				"\n"
				""BOARD_INDENT""
				"\x1b[38;5;154mSince you rolled a 6, you also get an extra turn!\x1b[0m" "\n\x1b[?25h"
				""BOARD_INDENT""
			);
			Sleep(1000);
			system("pause");
		}
		else
		{
			Sleep(750);
			*ouExtraTurn = FALSE;
			printf(
				"\n"
				""BOARD_INDENT""
				"Let's proceed to to the next turn." "\n\x1b[?25h"
				""BOARD_INDENT""
			);
			system("pause");
		}
	}

	// 8. Update player states
	// 8.1. Check if the player is eliminated, i.e. position is below zero.
	if (*ouTurnPlayerPos < 0)
	{
		Sleep(1000);
		Beep(250, 300);
		Beep(150, 800);
		Sleep(800);
		// Invalidate player state
		// Value has to be negative since elimination at turn 1 would 
		// overlap player's alive state (also = 1)
		*ouTurnPlayer = -(int)iuTurnCount;
		// Clear everything except for the game board
		printf("\x1b[2J\x1b[3J\x1b[H\x1b[?25l");
		print_map(
			*odPlayerPos1, *odPlayerPos2, *odPlayerPos3, *odPlayerPos4,
			*odPlayer1, *odPlayer2, *odPlayer3, *odPlayer4, iuTurn
		);
		printf("\n");
		// Eliminated while playing Solo
		if (*ouPlayersLeft == 1)
		{
			// Game ends in Solo mode
			*ouWinner = -1;

			// Show losing message
			printf(
				"\n"
				""BOARD_INDENT""
				"\x1b[91mUh oh, you stepped back too much and fell down!\x1b[0m"
			);
			Sleep(2000);
			printf(
				"\n"
				""BOARD_INDENT""
				"\x1b[94mThis game has come to an end. \x1b[97mNo one had won.\x1b[0m" "\n"
				""BOARD_INDENT"" "\x1b[?25h"
			);
			Sleep(1000);
			system("pause");
		}
		// Eliminated on multiplayer
		else
		{
			// Since eliminated, remove turn player from count
			(*ouPlayersLeft)--;
			// Show elimination message
			printf(
				"\n"
				""BOARD_INDENT""
				"\x1b[91mAs of turn \x1b[97m#%d\x1b[91m, \x1b[97mP%d \x1b[91mhas unfortunately been eliminated...\x1b[0m",
				iuTurnCount, iuTurn
			);
			Sleep(1000);
			if (*ouPlayersLeft != 1)
			{
				printf(
					"\n"
					""BOARD_INDENT""
					// Always plural in form
					"\x1b[93mThere are now \x1b[97m%d \x1b[93mplayers left.\x1b[0m" "\n"
					""BOARD_INDENT"" "\x1b[?25h",
					*ouPlayersLeft
				);
				system("pause");
			}
			else
				// All other players are eliminated
				switch (((*odPlayer1 == 1) << 3) + ((*odPlayer2 == 1) << 2) + ((*odPlayer3 == 1) << 1) + (*odPlayer4 == 1))	
				{
					case 0b1000:
						// Player 1 wins
						*ouWinner = 1;
						break;
					case 0b0100:
						// Player 2 wins
						*ouWinner = 2;
						break;
					case 0b0010:
						// Player 3 wins
						*ouWinner = 3;
						break;
					case 0b0001:
						// Player 4 wins
						*ouWinner = 4;
						break;
					default:
						fprintf(stderr, "%d", __LINE__);
						abort();
				}
		}
	}
	// 8.2. Check if player reaches tile 50, i.e. the winner.
	else if (*ouTurnPlayerPos == 50)
	{
		// Multiplayer game conclusion messages are handled within the main() function.
		// Just simply return the win code for 2P, 3P, or 4P, and then proceed to IIIB
		// 
		// Note:
		// 0xFFFF: Won by reaching tile 50
		// 0x0000: Won by last man standing
		if (*ouPlayersLeft > 1)
			*ouWinner = iuTurn + 0xFFFF0000;
		// As for solo mode, announce directly.
		else
		{
			// IIIA. Game ends in Solo mode
			*ouWinner = -1;
			// Announce endgame for Solo mode
			// Celebration beep
			Beep(800, 400);
			Beep(900, 400);
			Beep(1200, 400);
			Beep(1800, 1000);
			Sleep(1000);

			// Clear everything except for the game board
			printf("\x1b[2J\x1b[3J\x1b[H\x1b[?25l");
			print_map(
				*odPlayerPos1, *odPlayerPos2, *odPlayerPos3, *odPlayerPos4,
				*odPlayer1, *odPlayer2, *odPlayer3, *odPlayer4, iuTurn
			);
			printf("\n");

			// Show winning message
			printf(
				"\n"
				""BOARD_INDENT""
				"\x1b[92mAfter turn \x1b[97m#%u\x1b[92m, looks like you've reached the end!\x1b[0m" "\n"
				""BOARD_INDENT""
				"\x1b[38;5;212mCongratulations, this concludes your journey!\x1b[0m" "\n"
				""BOARD_INDENT""
				"\x1b[38;5;47mRejoice and be proud!\x1b[0m" "\n"
				""BOARD_INDENT"" "\x1b[?25h",
				iuTurnCount
			);
			Sleep(1000);
			system("pause");
		}
	}
	else
		*ouWinner = 0; // Just in case
}

// Entrypoint
int main(void)
{	
	// O. Declarations
	unsigned
		uDifficulty,
		uPlayersLeft,
		uTurn, uTurnCount, uValidTurn, uExtraTurn,
		uWinner; // Game winner
	long long
		lldAnswer, // Actual answer
		lldPlayerPrompt; // Player prompt
	int
		dPlayerPos1, dPlayerPos2, dPlayerPos3, dPlayerPos4, // Player positions
		dPlayer1, dPlayer2, dPlayer3, dPlayer4, // Player states
		dKeyPress,
		dDieInfo, // Die roll info
		dPenaltyInfo; // Corresponding penalty
	double
		lfCurrentSeed, // Seed for die roll
		lfPenaltySeed, // Seed for penalty
		lfExpSeed; // Seed for random expression

	// Exclusive declaration for console mode
	unsigned long mode;
	HANDLE hCmdOut;

	// Initialize variables with default values to avoid conflict
	uDifficulty = uPlayersLeft = uTurn = uTurnCount = uWinner = 0;
	dPlayerPos1 = dPlayerPos2 = dPlayerPos3 = dPlayerPos4 = 0;
	dPlayer1 = dPlayer2 = dPlayer3 = dPlayer4 = uExtraTurn = FALSE;
	lldAnswer = lldPlayerPrompt = 0;
	dKeyPress = dDieInfo = dPenaltyInfo = 0;
	lfCurrentSeed = lfExpSeed = 0.0;
	lfPenaltySeed = time(NULL) * 97664.267937; // WRONG.ANSWER in keypad
	
	// Enable console colors
	hCmdOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (GetConsoleMode(hCmdOut, &mode))
		SetConsoleMode(hCmdOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	else
	{
		printf("In order to play the game, you must have ANSI escape codes enabled.\n");
		printf("You may follow the instructions here to enable ANSI escape codes.\n");
		printf("https://superuser.com/questions/413073/windows-console-with-ansi-colors-handling/1300251#1300251");
		abort();
	}

	// I. Game setup
	// Title
	printf("A Walk in the Math Park!\n\n");
	// Select difficulty
	while (uDifficulty == 0)
	{
		printf(
			"Press a key according to the desired difficulty: \x1b[s\n"
			"    E) Easy    N) Normal    H) Hard"
			"\x1b[u"
		);
		dKeyPress = tolower(getch());
		switch (dKeyPress)
		{
			case 'e':
				printf("\x1b[92mEasy\x1b[0m\n\n");
				uDifficulty = DIFFICULTY_EASY;
				break;
			case 'n':
				printf("\x1b[94mNormal\x1b[0m\n\n");
				uDifficulty = DIFFICULTY_NORMAL;
				break;
			case 'h':
				printf("\x1b[91mHard\x1b[0m\n\n");
				uDifficulty = DIFFICULTY_HARD;
				break;
			default:
				printf(
					"\n\nInvalid key!"
					"\nPress any key to try again..."
				);
				dKeyPress = getch();
				printf(
					"\r\x1b[K"
					"\x1b[1F\x1b[K"
					"\x1b[1F\x1b[K"
					"\x1b[1F\x1b[K"
				);
		}
	}
	// Select player count
	while (uPlayersLeft == 0)
	{
		printf(
			"Press a key according to the desired number of players: \x1b[s\n"
			"    S) 1 player    D) 2 players    T) 3-players    Q) 4-players"
			"\x1b[u"
		);
		dKeyPress = tolower(getch());
		switch (dKeyPress)
		{
			case 's':
				printf("\x1b[94mSolo (1P)\x1b[0m\n\n");
				uPlayersLeft = 1;
				dPlayer1 = TRUE;
				break;
			case 'd':
				printf("\x1b[94mDuo (2P)\x1b[0m\n\n");
				uPlayersLeft = 2;
				dPlayer1 = dPlayer2 = TRUE;
				break;
			case 't':
				printf("\x1b[94mTrio (3P)\x1b[0m\n\n");
				uPlayersLeft = 3;
				dPlayer1 = dPlayer2 = dPlayer3 = TRUE;
				break;
			case 'q':
				printf("\x1b[94mQuad (4P)\x1b[0m\n\n");
				uPlayersLeft = 4;
				dPlayer1 = dPlayer2 = dPlayer3 = dPlayer4 = TRUE;
				break;
			default:
				printf(
					"\n\nInvalid key!"
					"\nPress any key to try again..."
				);
				dKeyPress = getch();
				printf(
					"\r\x1b[K"
					"\x1b[1F\x1b[K"
					"\x1b[1F\x1b[K"
					"\x1b[1F\x1b[K"
				);
		}
	}
	// Setup complete. Game can now start.
	printf(
		"\nYou're all set!"
		"\nJust take note of the following mathematical operations:\n"
		"\n\t\x1b[38;5;51m+\x1b[0m\tAddition"
		"\n\t\x1b[38;5;51m-\x1b[0m\tSubtraction"
		"\n\t\x1b[38;5;51m*\x1b[0m\tMultiplication"
		"\n\t\x1b[38;5;51m\\\x1b[0m\tQuotient extraction, ex. 29 \\ 7 = 4"
		"\n\t\x1b[38;5;51m%%\x1b[0m\tRemainder extraction, ex. 29 %% 7 = 1, since 29 / 7 = 4 r. 1"
		"\n\nPress any key to start playing! "
	);
	dKeyPress = getch();
	// II. Game proper
	uTurn = 1;
	uValidTurn = TRUE;
	// Loops until a winner is declared
	while (uWinner == 0)
	{
		// Turn proper
		get_turn(
			uDifficulty, uTurn, ++uTurnCount,
			&uPlayersLeft, &uWinner, &uExtraTurn,
			&dPlayer1, &dPlayer2, &dPlayer3, &dPlayer4,
			&dPlayerPos1, &dPlayerPos2, &dPlayerPos3, &dPlayerPos4,
			&dKeyPress, &dDieInfo, &dPenaltyInfo, &lfCurrentSeed, &lfPenaltySeed, &lfExpSeed,
			&lldAnswer, &lldPlayerPrompt
		);
		if (uWinner == 0)
		{
			// Next turn
			uValidTurn = FALSE;
			while (!uValidTurn)
			{
				// Do not change the turn player during extra turn
				if (!uExtraTurn)
					// The game turn rotates back to P1 after P4
					if (++uTurn > 4)
						uTurn = 1;
				// The turn will only be valid if the player state is 1, 
				// indicating they are still in the game.
				switch (uTurn)
				{
					case 1:
						if (dPlayer1 == 1)
							uValidTurn = TRUE;
						break;
					case 2:
						if (dPlayer2 == 1)
							uValidTurn = TRUE;
						break;
					case 3:
						if (dPlayer3 == 1)
							uValidTurn = TRUE;
						break;
					case 4:
						if (dPlayer4 == 1)
							uValidTurn = TRUE;
						break;
					default:
						fprintf(stderr, "%d", __LINE__);
						abort();
				}
			}
		}
		// III. Game conclusion
		// IIIA is found inside get_turn()
		// IIIB. Announce the winner for multiplayer mode
		else if (uWinner != -1)
		{
			// Celebration beep
			Beep(800, 400);
			Beep(900, 400);
			Beep(1200, 400);
			Beep(1800, 1000);
			Sleep(1000);

			// Clear everything except for the game board
			printf("\x1b[2J\x1b[3J\x1b[H\x1b[?25l");
			print_map(
				dPlayerPos1, dPlayerPos2, dPlayerPos3, dPlayerPos4,
				dPlayer1, dPlayer2, dPlayer3, dPlayer4, uTurn
			);
			printf("\n");

			// Tell what turn the other players were eliminated.
			if (dPlayer1 != 1 && dPlayer1 != 0)
			{
				printf(
					"\n"
					""BOARD_INDENT""
					"\x1b[97mP1\x1b[0m ended his/her journey at turn #%d...",
					abs(dPlayer1)
				);
				Sleep(2000);
			}
			if (dPlayer2 != 1 && dPlayer2 != 0)
			{
				printf(
					"\n"
					""BOARD_INDENT""
					"\x1b[97mP2\x1b[0m ended his/her journey at turn #%d...",
					abs(dPlayer2)
				);
				Sleep(2000);
			}
			if (dPlayer3 != 1 && dPlayer3 != 0)
			{
				printf(
					"\n"
					""BOARD_INDENT""
					"\x1b[97mP3\x1b[0m ended his/her journey at turn #%d...",
					abs(dPlayer3)
				);
				Sleep(2000);
			}
			if (dPlayer4 != 1 && dPlayer4 != 0)
			{
				printf(
					"\n"
					""BOARD_INDENT""
					"\x1b[97mP4\x1b[0m ended his/her journey at turn #%d...",
					abs(dPlayer4)
				);
				Sleep(2000);
			}

			// Show a tribute message to those who got eliminated
			if (dPlayer1 != 1 || dPlayer2 != 1 || dPlayer3 != 1 || dPlayer4 != 1)
			{
				printf(
					"\n"
					""BOARD_INDENT""
					"As painful as it is to see someone go, we must declare our winner."
				);
				Sleep(2000);
			}

			// Closing messages
			printf(
				"\n"
				""BOARD_INDENT""
				"\x1b[38;5;212mAfter \x1b[97m%u \x1b[38;5;212mturn%s that have passed...\x1b[0m",
				uTurnCount, uTurnCount > 1 ? "s" : ""
			);
			Sleep(1500);
			// Player wins by reaching tile 50
			if (((uWinner >> 16) & 0xFFFF) == 0xFFFF)
			{
				printf(
					"\n"
					""BOARD_INDENT""
					"\x1b[38;5;47mP%u \x1b[38;5;212mhas reached tile 50 and won this game!\x1b[0m",
					uWinner & 0xFFFF
				);
				Sleep(1500);
				printf(
					"\n"
					""BOARD_INDENT""
					"As for %s%s%s%sthere is still a next time.",
					dPlayer1 == 1 && (uWinner & 0xFFFF) != 1 ? "\x1b[97mP1, \x1b[0m" : "",
					dPlayer2 == 1 && (uWinner & 0xFFFF) != 2 ? "\x1b[97mP2, \x1b[0m" : "",
					dPlayer3 == 1 && (uWinner & 0xFFFF) != 3 ? "\x1b[97mP3, \x1b[0m" : "",
					dPlayer4 == 1 && (uWinner & 0xFFFF) != 4 ? "\x1b[97mP4, \x1b[0m" : ""
				);
			}
			// Player wins because other players are eliminated
			else
			{
				
				printf(
					"\n"
					""BOARD_INDENT""
					"\x1b[38;5;212mWe proudly declare \x1b[38;5;47mP%u \x1b[38;5;212mas our winner for this game!\x1b[0m",
					uWinner & 0xFFFF
				);
			}
			Sleep(2000);
			// Closing congratulatory message
			printf(
				"\n\n"
				""BOARD_INDENT""
				"\x1b[38;5;87mCongratulations! Rejoice and be proud!\x1b[0m"
			);
			Sleep(1500);
			// Game total end message
			printf(
				"\n"
				""BOARD_INDENT""
				"This concludes the game." "\n"
				""BOARD_INDENT""
				"Press any key to leave... \x1b[?25h"
			);
			dKeyPress = getch();
		}
	}
	return 0;
}
