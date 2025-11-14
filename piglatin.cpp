#include <iostream>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

inline bool is_pig_vowel(char ch, string::size_type pos)
{
  const string vowels = "aeiouAEIOU";
  bool result = false;
  if (vowels.find(ch) != string::npos)
  {
    result = true;
  }
  else if ((ch == 'y' || ch == 'Y') && pos > 0)
  {
    result = true;
  }
  return result;
}

inline string make_pig_latin(const string& word)
{
  string result;
  const string::size_type length = word.length();

  if (length == 0)
  {
    result = word;
  }
  else
  {
    string::size_type i = 0;

    while (i < length && !is_pig_vowel(word[i], i))
    {
      ++i;
    }

    
    if (i == 0)
    {
      
      result = word + "yay";
    }
    else if (i == length)
    {
      
      result = word + "ay";
    }
    else
    {
      
      if (i + 1 < length &&
          (word[i] == 'u' || word[i] == 'U') &&
          (word[i - 1] == 'q' || word[i - 1] == 'Q'))
      {
        ++i;
      }
      result = word.substr(i) + word.substr(0, i) + "ay";
    }
  }
  return result;
}

inline string make_english_again(const string& pig)
{
  string result;
  const string vowels = "aeiouAEIOU";
  const string::size_type length = pig.length();

  if (length >= 3 && pig.substr(length - 3) == "yay")
  {
    result = pig.substr(0, length - 3);
  }
  else if (length >= 2 && pig.substr(length - 2) == "ay")
  {
    string body = pig.substr(0, length - 2);
    string::size_type i = 0;
    
    for (; i < body.length(); ++i)
    {
      if (vowels.find(body[i]) != string::npos ||
          (body[i] == 'y' || body[i] == 'Y'))
      {
        break;
      }
    }
    if (i == 0)
    {
      result = body;
    }
    else
    {
      result = body.substr(i) + body.substr(0, i);
    }
  }
  else
  {
    result = pig;
  }
  return result;
}

int main(void)
{
  string text, word, out, line;
  char choice;
  bool continue_program = true;

  cout << "\tWelcome to the English <-> Pig Latin Translator\t\n"
       << "\tEt'slay anslatetray!\t\n\n";

  do
  {
    cout << "Choose your Fighter! \n"
         << "1) THE HAMMER (English to Pig Latin) \n"
         << "2) THE TRANSLATOR (Pig Latin to English) \n"
         << "3) Make like a pig and dash (Quit) \n\n"
         << "Enter your move (input # pwease UwU): ";
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choice)
    {
    case '1':
    {
      cout << "Enter English text here "
           << "(press Enter twice to finish): \n";
      text.clear();
      do
      {
        getline(cin, line);
        if (!line.empty())
        {
          text += line + '\n';
        }
      } while (!line.empty());

      word.clear();
      out.clear();
      for (string::size_type i = 0; i < text.length(); ++i)
      {
        if (isspace(text[i]) || ispunct(text[i]))
        {
          if (!word.empty())
          {
            if (!out.empty() && !isspace(out.back()))
            {
              out += " ";
            }
            out += make_pig_latin(word);
            word.clear();
          }
          out += text[i];
        }
        else
        {
          word += text[i];
        }
      }

      if (!word.empty())
      {
        if (!out.empty() && !isspace(out.back()))
        {
          out += " ";
        }
        out += make_pig_latin(word);
      }

      cout << "\nHere is ye Pig Latin: \n" << out << "\n\n";
      break;
    }
    case '2':
    {
      cout << "\nEnter Pig Latin text here "
           << "(press Enter twice to finish): \n";
      text.clear();
      do
      {
        getline(cin, line);
        if (!line.empty())
        {
          text += line + '\n';
        }
      } while (!line.empty());

      word.clear();
      out.clear();
      for (string::size_type i = 0; i < text.length(); ++i)
      {
        if (isspace(text[i]) || ispunct(text[i]))
        {
          if (!word.empty())
          {
            if (!out.empty() && !isspace(out.back()))
            {
              out += " ";
            }
            out += make_english_again(word);
            word.clear();
          }
          out += text[i];
        }
        else
        {
          word += text[i];
        }
      }

      if (!word.empty())
      {
        if (!out.empty() && !isspace(out.back()))
        {
          out += " ";
        }
        out += make_english_again(word);
      }

      cout << "\nHere is ye English again: \n" << out << "\n\n";
      break;
    }
    case '3':
    {
      continue_program = false;
      cout << "\nThank you for using the Pig Latin Translator! \n"
           << "May your bacon be crisp"
           << " and your Latin be piggy... \n\n"
           << "Bye now!" << endl;
      break;
    }
    default:
    {
      cerr << "Invalid! Please enter 1, 2, or 3 OINK OINK! \n\n";
      break;
    }
    }
  } while (continue_program);

  return 0;
}

