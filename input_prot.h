#ifndef INPUT_PROT_H_INC 
#define INPUT_PROT_H_INC


//double types validation functions
double input_protect(const char* prompt, const char* error_msg,
                     double min_val, double max_val);
double input_protect(const char* prompt, const char* error_msg, 
                     double min_val);
double input_protect_max(const char* prompt, const char* error_msg, 
                     double max_val);

//loNg type validation functions
long input_protect(const char* prompt, const char* error_msg,
                     long min_val, long max_val);
long input_protect(const char* prompt, const char* error_msg, 
                     long min_val);
long input_protect_max(const char* prompt, const char* error_msg, 
                     long max_val);

//char validation function
char input_protect(const char* prompt, const char* error_msg, 
                   const char* valid_chars);


#endif
