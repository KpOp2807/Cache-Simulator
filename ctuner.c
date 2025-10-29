/************************************************
 * This code was written by Angelo Maniacci - amm928     *
 * Group members:                                                                *
 *  Kaumil Patel - kap439                                                      *
 *  Kelvin Navarro - kn438                                                    *
 *  Harshil Kamdar - hdk29                                                   *
 ************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char* argv[]) {
   //metric is -p, target is -r, csim is -b, tracefile is -t, int best_[x] is the config parameters that best fit, and best_metric is the associated metric that is saved by best[x]
   char metric = 0, *csim = NULL, *tracefile = NULL;
   int best_s = -1, best_e = -1, best_b = -1;
   float best_metric, target = 0.0f;

   //Parse the arguments to get the data from the arguments line into the program
   for (int i = 1; i < argc; i++) {
      bool oob = i + 1 < argc; //Boolean check to keep index in bounds
      if (!strcmp(argv[i], "-p") && oob) {
         metric = argv[++i][0];
      } else if (!strcmp(argv[i], "-r") && oob) {
         target = atof(argv[++i]);
      } else if (!strcmp(argv[i], "-b") && oob) {
         csim = argv[++i];
      } else if (!strcmp(argv[i], "-t") && oob) {
         tracefile = argv[++i];
      }
   }

   //Main loop to find best cache configuration for up to 2^5 sets, up to 4 associativity, and block size of up to 2^5
   for (int s = 0; s <= 5; s++) {
      for (int E = 1; E <= 4; E++) {
         for (int b = 0; b <= 5; b++) {
            //arg is the arguments for csim, line is the output from csim, and hits, misses, and evicts are the values grabbed from the output of csim
            char arg[512];
            char line[512];
            int hits = 0, misses = 0, evicts = 0;
            snprintf(arg, sizeof(arg), "%s -s %d -E %d -b %d -t %s", csim, s, E, b, tracefile);

            FILE *fp = popen(arg, "r");
            while (fgets(line, sizeof(line), fp)) {
               sscanf(line, "hits: %d misses: %d evictions: %d", &hits, &misses, &evicts);
            }
            pclose(fp);

            best_metric = (metric == 'h') ? -1.0 : 101.0; //Sets best_metric to a baseline so it can be compared later
            bool metH = metric == 'h', metM = metric == 'm', metE = metric == 'e'; //Shorthand for boolean operations that check the state of metric
            int total = hits + misses; //Total accesses
            //evalMetric is the expected performance metric we're comparing to
            float evalMetric; 
            if (metH) {
               evalMetric = (hits * 100.0) / total;
            } else if (metM) {
               evalMetric = (misses * 100.0) / total;
            } else {
               evalMetric = (evicts * 100.0) / total;
            }

            //Check to see if we're meeting the target threshold
            bool valid = false;
            if (metH && evalMetric >= target) {
               valid = true;
            } else if ((metM || metE) && evalMetric <= target) {
               valid = true;
            }

            if (valid) {
               //Check to see if the current metric is the best one we've found so far
               bool isBetter = false;
               if (metH && evalMetric > best_metric) {
                  isBetter = true;
               }
               if ((metM || metE) && evalMetric < best_metric) {
                  isBetter = true;
               }
               if (evalMetric == best_metric && (s < best_s || (s == best_s && (E < best_e || (E == best_e && b < best_b))))) { //Ties are broken by choosing the smallest s, then E, then b
                  isBetter = true;
               }

               if (isBetter) { //Update our output variables if we found a new best
                  best_s = s;
                  best_e = E;
                  best_b = b;
                  best_metric = evalMetric;
               }
            }
         }
      }
   }

   if (best_s == -1) {
      printf("No valid configuration found\n"); //This will only run if we didn't find any valid configurations
   } else {
      printf("%s -s %d -E %d -b %d -t %s\n", csim, best_s, best_e, best_b, tracefile); //Final output: "./csim-ref -s best_s -E best_e -b best_b -t tracefile\n"
   }
   return 0;
}