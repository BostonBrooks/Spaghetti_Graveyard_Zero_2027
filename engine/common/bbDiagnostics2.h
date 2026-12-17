
//The new diagnostic macros work silently if no optional
//description is supplied. This is achieved using GNU17's
//__VA_OPT__ and __VA_ARGS__. Macros evaluate to values using
//GNU17's statement expressions


//for example, bbHere() prints the file and line number, etc
//bbDebug(...) prints the file and line number, etc and a
//diagnostic message. Using __VA_ARGS__ we can make bbDebug()
//perform the same function as bbHere()

// Statement expressions allow macros to act as inline filters.
//
// bbErr() evaluates its argument exactly once. If the
// resulting flag is of type bbFlagType_error, bbErr()
// returns that flag from the enclosing function.
// Otherwise, bbErr() evaluates to the original flag.
//
// An optional diagnostic message may be supplied.
// Without a message, error propagation is silent.

//bbTry does the same as bbErr, but the flag must be bbSuccess for the
//function to continue.

//bbTryGoto is like bbTry, but instead of returning the
//flag from the enclosing function, it jumps forward to some label
// The label identifies some cleanup code to execute if the argument
// evaluates to something other than bbSuccess

//bbAssert remains the same, but now we can write
//bbAssert(!function());
//to abort if the function doesnt evaluate to bbSuccess

//Macro	      Trigger	            Action
//bbErr	      Error-type flag	    Return flag
//bbTry	      Any non-success flag	Return flag
//bbTryGoto   Any non-success flag	Jump to cleanup label
//bbAssert	  False expression	    Abort