#ifndef YCS_RESULT_THRESHOLDS_H
#define YCS_RESULT_THRESHOLDS_H

/* Recovered Type-C/Lightning result cutoffs, in volts. Keep the 0.1 literal
 * as double: the stock Type-C signal branch promotes float32 to double. */
#define YCS_RESULT_GROUND_V 0.1
#define YCS_RESULT_GROUND_SENSE_V 0.4f
#define YCS_RESULT_OPEN_V 2.3f
#define YCS_RESULT_OVERLOAD_V 10.0f

#endif
