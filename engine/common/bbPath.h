#ifndef BB_PATH_H
#define BB_PATH_H
#include "bbDiagnostics.h"
#include "bbFlag.h"
#include "bbIntTypes.h"



static bbFlag bbPath_stripSlashes(char *path) {
    U32 in_position = 0;
    U32 out_position = 0;
    char prev = 0;
    bool has_slashes = false;

    while (1) {
        char c = path[in_position++];

        if (c == '\\') c = '/';
        if (c == '/') has_slashes = true;

        if (prev == '/' && c == '/') {
            continue;
        }

        path[out_position++] = c;

        if (c == '\0') break;

        prev = c;
    }


    return has_slashes ? bbContinue : bbBreak;
}


static bbFlag bbPath_stripDots(char *path) {


    U32 in_position = 0;
    U32 out_position = 0;
    char prev = '/';

    //update when writing '/' to path[out_position]
    bool has_slashes = false;

    if (path[0] == '\0') {
        return bbBreak;

    }

    while (1) {
        char c = path[in_position];

        if (c == '\0') {
            path[out_position] = '\0';
            break;
        }
        if (c == '.') {
            if (prev == '/') {
                if (path[in_position+1] == '\0') {
                    path[out_position] = '\0';
                    break;
                } else if (path[in_position+1] == '/') {
                    in_position+=2;
                    continue;
                }
            }

            //preserve /../ for now
        }

        path[out_position++] = c;
        if (c == '/') has_slashes = true;
        prev = c;
        in_position++;
    }

    return has_slashes ? bbContinue : bbBreak;
}






bbFlag bbPath_pop(char* path, I32* out_position) {

    I32 position = *out_position;

    if (position == 0) return bbEmpty;
    if (position < 0) return bbFail;

    while (1) {

        char c = path[position];

        if ()



    }
}


bbFlag bbPath_reduce(char* path) {

    U32 in_position = 0;
    U32 out_position = 0;



    return bbSuccess;
}


/// Performs lexical path normalisation without accessing the filesystem.
/// Resolving ".." across symbolic links may change the path's meaning.
static bbFlag bbPath_normalise(char* path) {
    bbTry(bbPath_fixSlashes(path));
    bbTry(bbPath_reduce(path));
    return bbSuccess;
}



#endif //BB_PATH_H