#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> // obrzydliwe

char vals['z'] = {0};
char* instructions = "gorbbogrvgvbgbroobvrrbrvgobboborobbgrbbgrooobovbbgobrbrobrrbrboooorvrrborogvgrbobbovgboogorbbobbvobvrbgvroogvrogbgrvggrbvrovrbgbovorbgovbvobvbrbgogrovbobobgobgovgvovvvgvvvrrrbbggbgvooovvbgroggoboobvvbgbboorobvbvobgbbbbvrbobgbvrrbbrrvvboobvrbgvbobovobgovvgbvgvovbggvvovrggbrrborggrbrrorvogbrobrggoorogvgbrvbobogggoborrggrgbvobbogobgvovbvvvobvorvgobrbogorovbgvvbbobbgrrogrogbrrggoorovbbboobvvoorvggbbogovbbovgbrovgobvgrrrovgogggbobbooovvbbbrgogobggoovgrbbvgvbogrggogbrvogvbgbbrvvvvbboorboorrbbgorbgorrorrvgoobbbvbooooggvborgbgggbgorogbvbgogvvbobvbbbbogogvvovgvrbggbggrovooooobvbbgboobobvbvgrogovbbvbvrbgovoorbogorbrobggrggooovbbbrogbvgoboorgvbrogoogrgrgoovorororbvorvvrggbbvbrgvboovovrborggrbvbbgboooogvbborrrbvvrvrrrogvborobvrboorrrgbogooogorbrbbgrvgvbbvrvbbgovggrogbvbbbgvgroogoovbbbvvoorvvorroobobvoogbrorrobovgobbgbovbroovvggvroggovbbbvvbbovogogbgoogrgbvbrrogvvororvrbgoovbrrgobvoobvgoogrvborbgbbgrorbgvoorgoboobgvvvvgvbbbovobroorvgbbbbovgbvbvgrgbvbovbrbgbbrvvrgrgooooorbbobgorvgoogvgrrovvrbobrbbvrgbrvrvrvgboobvrrbgbvggggoovbbbbrovvbgbroboboborggbrgbgobrogboorrrbbvgvboorr";

int part1(char* ins) {
    int marker = 0;

    for(int j=0;j<strlen(ins);j++) {
        char instruction = ins[j];
        int offset = marker % 6; 

        if(vals[instruction] <= offset) {
            marker += (6-vals[instruction]);
            offset = marker % 6;
        }
        
        marker += vals[instruction] - offset;
    }

    return marker;
}

char charAt(int i) {
    return (i==0 ? 'r' : (i==1 ? 'o' : (i==2 ? 'y' : (i == 3 ? 'g' : (i == 4 ? 'b' : 'v'))))); // cooo za syf
}

// tutaj mogłem pewnie wykorzystać algorytm z part1 żeby nie tworzyć nowego stringa a liczyć zoptymalizowaną sekwencję na podstawie ilości occurence ale wykazałem się lenistwem.
int part2(char* ins) {
    int entries['z'] = {0};
    int chars = strlen(ins);
    int charsToAlloc = chars;

    for(int j=0;j<chars;j++)
        entries[ins[j]]++;
      
    char* seq = calloc(chars, sizeof(ins));

    int offset = 0;
    while(charsToAlloc > 0) {
        // look for current char first
        // if not found search for the one furthest

        char x = charAt(offset);
        if(entries[x] > 0) {
            for(int i=0;i<entries[x]; i++) {
                seq[chars-charsToAlloc] = x;
                charsToAlloc--;
            }
            entries[x]=0;
        }

        offset = (offset+5)%6;
    }

    int distance = part1(seq);

    free(seq);

    return distance;
}

int main() {
    vals['r'] = 0;
    vals['o'] = 1;
    vals['y'] = 2;
    vals['g'] = 3;
    vals['b'] = 4;
    vals['v'] = 5;

    printf("distance: %d\n", part1(instructions));
    printf("rearranged: %d\n", part2(instructions));

    return 0;
}