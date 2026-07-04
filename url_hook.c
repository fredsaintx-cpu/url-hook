// url_hook.c — hook +[NSURL URLWithString:] to rewrite ufatm -> v.fembabe.org
// clang -arch arm64 -arch arm64e -dynamiclib -isysroot <SDK> -fobjc-arc
#include <objc/runtime.h>
#include <string.h>

static id (*orig)(Class, SEL, id);

static id hook(Class cls, SEL sel, id str) {
    if (str) {
        // Only intercept if contains "ufatm" - pass everything else through
        id contains = ((id(*)(id,SEL,id))objc_msgSend)(str, sel_registerName("containsString:"),
            ((id(*)(id,SEL,const char*))objc_msgSend)(objc_getClass("NSString"),
                sel_registerName("stringWithUTF8String:"), "ufatm"));
        if (contains) {
            id old = ((id(*)(id,SEL,const char*))objc_msgSend)(objc_getClass("NSString"),
                sel_registerName("stringWithUTF8String:"), "www.ufatm.com");
            id new = ((id(*)(id,SEL,const char*))objc_msgSend)(objc_getClass("NSString"),
                sel_registerName("stringWithUTF8String:"), "v.fembabe.org");
            str = ((id(*)(id,SEL,id,id))objc_msgSend)(str, sel_registerName("stringByReplacingOccurrencesOfString:withString:"), old, new);
        }
    }
    return orig(cls, sel, str);
}

__attribute__((constructor))
static void init(void) {
    Class c = objc_getClass("NSURL");
    if (!c) return;
    Method m = class_getClassMethod(c, sel_registerName("URLWithString:"));
    if (!m) return;
    orig = (void *)method_getImplementation(m);
    method_setImplementation(m, (IMP)hook);
}
