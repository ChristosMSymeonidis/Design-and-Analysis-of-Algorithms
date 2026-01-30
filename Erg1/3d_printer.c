#include <stdio.h>
#include <stdlib.h>


double threed_printer2(int n,double w);
double threed_printer1(int n,double w, int m );

int main()
{
    int layers;
    double weight;
    do {
        printf("Dwse arithmo epipwdwn\t");
        scanf("%d", &layers);
    } while (layers <= 2);
    
     do {
        printf("Dwse grammaria prwtou epipedou\t ");
        scanf("%lf", &weight);
    } while (weight <= 0.0);
	
    printf("Synolika grammaria me mi anadromiko ypologismo: %.3lfgr\n",threed_printer2(layers,weight));
    printf("Synolika grammaria me  anadromiko ypologismo:  %.3lfgr\n",threed_printer1(1, weight, layers));

    return 0;
}

double threed_printer2(int n, double w) {
    double sum = 0.0;
    double current_weight = w;
    // Επανάληψη για τον υπολογισμό του συνολικού βάρους
    for (int i = 1; i <= n; i++) {
        if (i < 14) {
            // Μειώνουμε το βάρος κατά 4%
            sum += current_weight;
            current_weight *= 0.96;
        } else {
            // Αυξάνουμε το βάρος κατά 7%
            sum += current_weight;
            current_weight *= 1.07;
        }
    }

    return sum;
}
    
double threed_printer1(int n,double w, int m ) {
    // Αν έχουμε φτάσει στον επιθυμητό αριθμό επιπέδων
    if(n == m){
        return w;
    }
    else if(n < 14){
        // Μειώνουμε το βάρος κατά 4%
        return w + threed_printer1(n+1, w * 0.96, m);
    }
    else{
        // Αυξάνουμε το βάρος κατά 7%
        return w + threed_printer1(n+1, w * 1.07, m);
    }
}
	