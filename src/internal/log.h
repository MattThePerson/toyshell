#ifndef TSH_LOG_H
#define TSH_LOG_H

#define _PURP "\e[0;95m"
#define _YELL "\e[0;33m"
#define _BLUE "\e[0;34m"
#define _RSET "\e[0m"

#ifdef NDEBUG
#define DEBUG(M, ...)
#else
#define DEBUG(M, ...)                                                                              \
    fprintf(stderr, "%s[DEBUG] %s%s%s:%s%d%s: " M "\n", _PURP, _YELL, __FILE__, _RSET, _BLUE,      \
            __LINE__, _RSET, ##__VA_ARGS__)
#endif // NDEBUG

#define DEBUGS(X) DEBUG("[string] '%s'", X);
#define DEBUGD(X) DEBUG("[int] '%d'", X);
#define DEBUGZU(X) DEBUG("[size_t] '%zu'", X);
#define DEBUGC(X) DEBUG("[char] '%c'", X);

#endif // TSH_LOG_H
