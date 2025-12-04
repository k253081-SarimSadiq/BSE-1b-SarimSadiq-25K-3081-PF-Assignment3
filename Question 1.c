#include <stdio.h>

int yearcount = 1;

float calculateRepayment(float loan, float interestRate, int years, float installment) {

    if (loan <= 0 || years == 0) {
        return 0;
    }

    float interest = loan * interestRate;
    loan += interest;

    float payment = installment;
    if (payment > loan) {
        payment = loan;
    }

    printf("Year %d: Remaining loan before payment = %.2f\n", yearcount, loan);

    loan -= payment;  
    yearcount++;

    return payment + calculateRepayment(loan, interestRate, years - 1, installment);
}

int main() {
    float loan = 100000;
    float interestRate = 0.05;
    int years = 3;
    float installment = 40000;

    printf("Repayment Schedule:\n");
    float totalPaid = calculateRepayment(loan, interestRate, years, installment);

    printf("\nTotal repayment over %d years = %.2f\n", years, totalPaid);

    return 0;
}


