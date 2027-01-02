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

    if (out_position == 2 && path[0] == '/') {
        return bbBreak;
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

    if (out_position == 0) {
        path[0] = '.';
        path[1] = '\0';
        return bbBreak;
    }



    return has_slashes ? bbContinue : bbBreak;
}



/**Should only be called by bbPath_normalise())
 * Preconditions:
 *    path is non-empty.
 *    path is not "." or "/".
 *     path does not contain backslashes.
 *     path does not contain consecutive slashes.
 *     path does not contain single-dot components.
 **/
static bbFlag bbPath_reduce(char* path) {
    U32 token_indices[64];
    U32 in_position = 0;
    U32 out_position = 0;
    U32 token_count = 0;
    bool has_leading_slash = false;
    bool has_tailing_slash = false;

    if (path[0] != '/') {
        token_indices[0] = 0;
        token_count++;
        in_position++;
    } else {
        has_leading_slash = true;
        in_position++;
    }
    while (1) {
        if (path[in_position] == '\0') break;

        if (path[in_position] == '/') {
            token_indices[token_count] = in_position+1;
            token_count++;
            if (token_count == 64) {return bbOutOfSpace;}
        }
        in_position++;

    }

    if (path[in_position-1] == '/') {
        in_position--;
        token_count--;
        has_tailing_slash = true;
    }


    //generate list of tokens to keep
    U32 keep_tokens_reversed[64];
    U32 keep_tokens_count = 0;
    U32 token_position = token_count - 1;
    U32 pending = 0; //Pending what?
    while (1) {
        char* token = &path[token_indices[token_position]];

        if (token[0] == '.' && token[1] == '.' &&
            (token[2] == '\0' || token[2] == '/')) {

            //token as a double dot

        } else {
            //token is not a double dot
        }

        token_position--;
    }

    //handle leading slash
    //overwrite tokens in place

    //handle tailing slash
}


/// Performs lexical path normalisation without accessing the filesystem.
/// Resolving ".." across symbolic links may change the path's meaning.
static bbFlag bbPath_normalise(char* path) {
    bbPath_stripSlashes(path);
    bbPath_stripDots(path);
    bbPath_reduce(path);
    return bbSuccess;
}



#endif //BB_PATH_H