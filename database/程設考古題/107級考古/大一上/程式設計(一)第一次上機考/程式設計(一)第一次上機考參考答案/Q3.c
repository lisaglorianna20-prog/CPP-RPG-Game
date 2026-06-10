/* Program for calculating power of bill */

#include <stdio.h>
#include <stdlib.h>

int main()
{
	int    account;                                               /* dedine account, bill, power usage, use code, peak, off_peak*/
	double bill, power_value, peak, off_peak;
	char   use_code;

	printf("Please enter your account number, power usage in kwh, use code(R,C,I).\n");
	scanf("%d %lf %c", &account, &power_value, &use_code);

	switch (use_code)
	{
		case 'R':
			bill = 6.00 + power_value * 0.052;
			printf("\nYour bill is %lf\n", bill);
			break;

		case 'C':
			if (power_value < 1000)                                    /* power usage < 1000 */
			{
				bill = 60;
				printf("\nYour bill is %lf\n", bill);
			}
			else if (power_value > 1000)
			{
				bill = 60.00 + (power_value - 1000) * 0.045;
				printf("\nYour bill is %lf\n", bill);
			}
			break;

		case 'I':
			printf("\nPlease enter power usage of peak hours, power usage of off-peak hours\n");
			scanf("%lf %lf", &peak, &off_peak);

			if (peak < 1000)                                           /* peak hours < 1000 */
			{
				if (off_peak < 1000)							       /* off-peak hours < 1000 or off-peak hours >1000 */
				{
					bill = 76.00 + 40.00;
					printf("\nYour bill is %lf\n", bill);
				}
				else if (off_peak > 1000)
				{
					bill = 76.00 + 40 + (off_peak - 1000) * 0.028;
					printf("\nYour bill is %lf\n", bill);
				}
			}
			else if (peak > 1000)                                      /* peak hours > 1000 */
			{
				if (off_peak < 1000)                                   /* off-peak hours < 1000 or off-peak hours >1000 */
				{
					bill = 76.00 * (peak - 1000) + 40.00;
					printf("\nYour bill is %lf\n", bill);
				}
				else if (off_peak > 1000)
				{
					bill = 76.00 * (peak - 1000) + 40 + (off_peak - 1000) * 0.028;
					printf("\nYour bill is %lf\n", bill);
				}
			}
			break;

		default:
			printf("Use code is error!\n");
	}

	system("pause");
	return 0;
}




