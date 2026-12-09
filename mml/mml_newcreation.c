// Hungarian Dance No. 5 - Johannes Brahms (public domain)
#include "mml_lib.h"

int main(int argc, char *argv[])
{
    char mml[] =
        "T120 @2 Q7 V5 "
        // Section starting at bar 69
        "O4 D4. G8 " // 069
        "O4 B-4. G8 " // 070
        "O4 G-4. G16 A16 " // 071
        "O4 G2 " // 072
        "O4 E-4. F16 G16 " // 073
        "O4 D2 " // 074
        "O4 C16 O3 B-16 B-16 A16 A8. O4 D16 " // 075
        "O3 G2 " // 076
        "O4 D8. G16 B-16 O5 D16 G16 B-16 " // 077
        "O6 D4. O5 B-8 " // 078
        "O5 A4. B-16 O6 C16 " // 079
        "O5 B-2 " // 080
        // Section starting at bar 81
        "O6 E-16 F16 G16 E-16 D16 E-16 F16 D16 " // 081
        "O6 C16 D16 E-16 C16 O5 B-16 O6 C16 D16 O5 B-16 " // 082
        "O6 C16 O5 B-16 B-16 A16 A8. O6 D16 " // 083
        "O5 G4 O6 G8 R8 " // 084
        "O6 D4 D4 " // 085
        "O6 E-4. D8 " // 086
        "R8 O6 C4 O5 B16 O6 C16 " // 087
        "O6 D16 C16 O5 B16 O6 D16 C4 " // 088
        "O6 C4 C4 " // 089
        "O6 D4. C8 " // 090
        "R8 O5 B-4 A16 B-16 " // 091
        "O6 C16 O5 B-16 A16 O6 C16 O5 B-4 " // 092
        "O5 A4 A4 " // 093
        "O6 C8 O5 B-4 A8 " // 094
        "O5 A8 G4 G-16 G16 " // 095
        "O5 A16 G16 G-16 A16 G8 R8 " // 096
        // Section starting at bar 97
        "O6 D8 R4 R16 O5 D16 " // 097
        "O5 E8 R8 G-8 R8 " // 098
        "O5 G8 G4 G-16 G16 " // 099
        "O5 A20 G20 G-20 G20 A20 G8 R8 " // 100
        "T90 O6 E-8 R8 D8 R8 " // 101
        "T70 Q8 O5 G2 " // 102
    ;

    mml_to_wav(mml, "hungarian_dance5.wav");

    // --wav-only: create the WAV without playing it.
    if (argc > 1 && strcmp(argv[1], "--wav-only") == 0)
        return 0;

    return system("afplay hungarian_dance5.wav") == 0 ? 0 : 1;
}