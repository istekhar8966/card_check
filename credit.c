#include <cs50.h>
#include <stdbool.h>
#include <stdio.h>

bool validate(long card_number);
string which_card(long number);

int main(void) {
  long card_number;

  // take card number from user
  do {
    card_number = get_long("Number: ");
  } while (card_number < 0);

  // To test with a valid card number. just uncomment this and dont forget to
  // comment user input.
  /*
   long test_number = 371234567890120;
   card_number = test_number;
  */

  if (!validate(card_number)) {
    printf("INVALID\n");
  } else {
    printf("%s\n", which_card(card_number));
  }
}

bool validate(long number) {
  int sum = 0;
  int position = 0;

  // get length
  long temp = number;
  int length = 0;

  while (temp > 0) {
    temp /= 10;
    length++;
  }

  while (number > 0) {

    int digit = number % 10;

    // we decide when to double
    if ((length % 2 == 0 && position % 2 == 0) ||
        (length % 2 == 1 && position % 2 == 1)) {

      int n = digit * 2;

      if (n > 9) {
        n -= 9;
      }

      sum += n;

    } else {
      sum += digit;
    }

    number /= 10;
    position++;
  }

  return (sum % 10 == 0);
}

string which_card(long number) {
  int length = 0;
  long temp = number;

  while (temp > 0) {
    temp /= 10;
    length++;
  }

  temp = number;

  while (temp >= 100) {
    temp /= 10;
  }

  int first_two = temp;
  int first_one = first_two / 10;

  if (length == 15 && (first_two == 34 || first_two == 37)) {
    return "AMEX";
  } else if (length == 16 && (first_two >= 51 && first_two <= 55)) {
    return "MASTERCARD";
  } else if ((length == 13 || length == 16) && first_one == 4) {
    return "VISA";
  } else {
    return "INVALID";
  }
}
