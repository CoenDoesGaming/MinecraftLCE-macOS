#pragma once

// SAL annotations carry static-analysis metadata on Windows and no runtime
// behavior; erase them for Apple Clang.
#define _In_
#define _In_opt_
#define _In_z_
#define _Out_
#define _Out_opt_
#define _Inout_
#define _Inout_opt_
#define _Printf_format_string_
#define _Ret_maybenull_
#define _Success_(x)
