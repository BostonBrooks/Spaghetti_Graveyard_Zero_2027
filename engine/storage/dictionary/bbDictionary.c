#include "engine/storage/dictionary/bbDictionary.h"

#include <stdlib.h>
#include <string.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbIntTypes.h"
#include "engine/common/bbString.h"
#include "engine/common/bbDiagnostics.h"


typedef struct {
    char* key;
    //hash should always be non-zero
    U32 hash;
    bbHandle value;
} bbDictionary_entry;

typedef struct {
    I32 size;
    bbDictionary_entry *entries;
} bbDictionary_bin;


typedef struct bbDictionary {
    I32 num_bins;
    I32 min_bin_size;
    bbDictionary_bin bins[];
} bbDictionary;

///512 random numbers for 512 8 bit characters
static U32 scatter[] =

{2886045308, 4226551813, 1291479356, 35740589,1907550692, 512200041, 2584423815, 3957163293, 2559948719, 1205635383, 2396163764, 3344277976, 4289411985, 1357624939, 996606471, 396125615, 1793634401, 2938572441, 1162329311, 1991021965, 3773631172, 3317678531, 3079887347, 3189731929, 3343251410, 3884418698, 2412065607, 3265774319, 1044093729, 2829685109, 3416699999, 66296474, 1796364685, 1392349109, 650796472, 749062610, 2495035830, 2639237722, 3865788151, 3577725854, 3192038989, 3831552999, 1879404992, 1713116756, 3305868136, 3287100976, 1579174089, 3545394800, 3941432350, 3191888910, 1995810153, 938099837, 3882192506, 1237998427, 2381128092, 937785642, 267448161, 3300268921, 3456126850, 1332106458, 3078953140, 3911717894, 3665319668, 2015859315, 1305189292, 3942567263, 3670224217, 2290304338, 973633100, 3381460222, 2413402141, 3982463466, 4120965052, 1045248594, 1235134558, 2496207292, 3569425410, 2595067911, 3627846836, 1417250855, 3075465705, 2113835050, 805590260, 2129423811, 3878233021, 37830373, 654334156, 4265286540, 382647698, 1049238590, 1896904742, 126538056, 1530538027, 722863497, 3001740873, 2458802915, 101126138, 2363366949, 3242171575, 3802420061, 4029672733, 2883306299, 4138219173, 2551051729, 346727920, 2281404623, 997207589, 3644933683, 1456079804, 3486444529, 204831332, 3181750868, 796905351, 1971362412, 2743320905, 548763307, 325144401, 2716435270, 3062453433, 1931759619, 3668165075, 1012213395, 2335400578, 3786555259, 1454973806, 332311908, 3408313315, 1927719245, 3352672052, 2518354672, 3051460400, 3710773423, 1945871820, 606338575, 704624623, 2277608329, 592639078, 1574209225, 3242739116, 3817745497, 3361497704, 1311806511, 3925100289, 3942098637, 3262047641, 3441295417, 1223637013, 4123147407, 1045011897, 893890371, 709223610, 979710750, 229276960, 2895715773, 2236621221, 3737529175, 2135775441, 2004753336, 2754625243, 1296161984, 1169892845, 2056751655, 1712852366, 2857913812, 105673257, 3065990649, 896056262, 2544170907, 846741495, 1732512064, 2895603001, 1465784328, 1966201412, 787291569, 1076495959, 2652296640, 2708589888, 3306671627, 3998702677, 3992607660, 278384850, 2477513965, 2262320810, 423862907, 2462297611, 291011972, 188390762, 787110317, 2471081810, 3314439658, 370971486, 1915426087, 3020026555, 1406185132, 2325971138, 61745391, 1397383939, 1297539832, 4080045624, 149225539, 2698938775, 3492494767, 378708486, 1697835865, 3939633252, 888002534, 3062555548, 3415954558, 4192783847, 2446366429, 83186194, 2716474285, 884136384, 132511020, 1958669148, 127253025, 615920773, 2406686312, 2828946386, 95205971, 2058301307, 3775869939, 4136512043, 2734594191, 1734302735, 4079433803, 2255016785, 3255465586, 2073112836, 3375951308, 3601884637, 1456087441, 36153536, 2451048928, 687252986, 222059325, 2515507670, 1666715434, 3536524773, 2672928170, 4164873710, 1372478452, 4294215172, 3606613765, 882656138, 2915496120, 1594442320, 4119991995, 728028222, 3741677357, 149098711, 3773195940, 1729505544, 3188582510, 3722448712, 498829524, 3269070957, 4165000356, 1496271718, 221774853, 2316654932, 1744479789, 782516411, 4077041030, 2381964606, 1610223273, 2883204511, 3974009888, 1807542641, 1098980728, 1733955745, 2976638610, 2068549291, 378655483, 3686475583, 585640999, 2463345356, 4219442063, 364313542, 2263627227, 1865919490, 3679000029, 2662879264, 3867683965, 2272573982, 3953864830, 40501529, 560234268, 704885722, 669856897, 2447064509, 1704961260, 2189842397, 1648755879, 2127923428, 594875424, 86716785, 3614520160, 917388794, 4265515823, 3654385254, 552500300, 3937599560, 3956889414, 371055114, 2845405795, 3444216135, 2966941432, 2612176770, 2034257230, 1832888920, 3035626029, 4129321494, 4130327663, 60070516, 706039877, 315785126, 974462164, 2301398943, 3449224474, 3495091375, 1064467405, 300604407, 3844093122, 156980117, 414121819, 1436193538, 2755424861, 653269170, 81592590, 1707030645, 601681391, 4034906491, 1319903856, 2961023876, 1498021308, 3093219179, 3143969599, 837383193, 2301486014, 2989261916, 982636182, 3224384723, 331002989, 4204704976, 4054204586, 210529806, 1490552918, 777723406, 1769882191, 3929127567, 4292790187, 39157781, 75794199, 2728967758, 3141885188, 3538050677, 4035411316, 1519132212, 1301191237, 3305937524, 23033260, 1235847114, 2300156511, 738854427, 1038528844, 1142245798, 2201142612, 2733394735, 2922400297, 652816481, 3822848225, 2811281355, 1005863605, 2437302700, 377936147, 1809836857, 1090236552, 3976359623, 898983822, 1201599428, 2088585342, 1048125318, 4251584500, 2583653060, 4051915395, 1162762962, 1134106185, 779027241, 1323008027, 1189981397, 787956798, 1202103047, 2755783734, 1331377414, 962228743, 4215185536, 3370815346, 3891031252, 2937572526, 1915249331, 1958936297, 4229767520, 3394668949, 4228175133, 190262853, 3750754992, 3889959852, 3399242498, 2053896760, 3786557747, 2571486269, 3415665034, 1392555854, 1476778087, 3805706250, 2202026328, 3992044157, 3981545842, 4158161497, 3756992041, 373045092, 3571171579, 523976764, 3820636138, 2182972220, 113278982, 3057515614, 2515693615, 1439106090, 1063603869, 3534069222, 2006683059, 1731448232, 3760516400, 55490180, 3759771415, 275918358, 1999161779, 2364156207, 1510991326, 816866820, 3960172473, 3978447032, 3819001635, 784129595, 144777468, 2312967487, 430213931, 3028070306, 2558183251, 3680974119, 1619449044, 3179692036, 2815320977, 2642424245, 2719296103, 3910492844, 1060124177, 3820083719, 2177581026, 2621248695, 1538479996, 3512484599, 3011716666, 4006435281, 979196112, 2690433678, 323959297, 211260266, 2695768217, 2217059380, 992888229, 2868301020, 456355300, 3207800445, 3815542495, 522942618, 3154978794, 4113196115, 4270962140, 1183901157, 4011605542, 212060699, 197257388, 495276829, 2542986361, 1250254049, 2390536425, 2514612725, 1879317443, 8776580, 898281639, 1480825183, 4238122999, 2345355978, 1675765749, 3092060328, 4285933380, 2139186866, 543813531, 3470771345, 4184485961, 3263687179, 1353362813, 1990405269, 1310858679, 1708767459, 1201373438, 2912514020, 123735128, 1126832558};

///assign str to pseudorandom bin
U32 hash_function(unsigned char *str)
{
    U32 hash_value = 5381;
    U32 next;
    I32 i = 0;
    I32 c = str[i];

    while (c!='\0' && c != '\n')
    {
        U32 d = scatter[c];
        hash_value = hash_value * 33 + d;
        i++;
        c = str[i];
    }

    if (hash_value == 0) hash_value = 362436;
    return hash_value;
}

bbFlag bbDictionary_new(bbDictionary** Dict, I32 num_bins, I32 min_bin_size) {
    bbDictionary* dict = (bbDictionary*) malloc(sizeof(bbDictionary)+num_bins*sizeof(bbDictionary_bin));
    bbAssert( dict!= NULL, "malloc failed\n");

    dict->num_bins = num_bins;
    dict->min_bin_size = min_bin_size;
    for (I32 i=0; i<num_bins; i++) {
        dict->bins[i].size = 0;
        dict->bins[i].entries = NULL;
    }

    *Dict = dict;
    return bbSuccess;
}


/// delete an existing dictionary
bbFlag bbDictionary_delete(bbDictionary* dict) {
    for (I32 i=0; i<dict->num_bins; i++) {
        free(dict->bins[i].entries);
    }

    free(dict);
    return bbSuccess;
}

static bbFlag bbDictionary_increase_bin_size(bbDictionary* dict, I32 bin_number) {
    bbDictionary_bin* bin = &dict->bins[bin_number];
    I32 old_size = bin->size;
    I32 new_size = old_size == 0 ? dict->min_bin_size : old_size * 2;

    bbDictionary_entry* new_entries = realloc(bin->entries, sizeof(bbDictionary_entry)*new_size);
    bbAssert( new_entries != NULL, "realloc failed\n");

    for (I32 i = old_size; i<new_size; i++) {
        new_entries[i].hash = 0;
        new_entries[i].value = (bbHandle){0};
        new_entries[i].key = NULL;
    }
    bin->entries = new_entries;
    bin->size = new_size;
    return bbSuccess;
}

///Add a key value pair to the dictionary
///if the key exists replace its value, return a handle if asked, return bbFull
///return bbSuccess
bbFlag bbDictionary_add(bbDictionary* dict, const char* key, bbHandle value,bbHandle* entry_handle) {
    U32 hash = hash_function(key);
    U32 bin_number = hash % dict->num_bins;
    U32 old_bin_size = dict->bins[bin_number].size;
    bbDictionary_bin* bin = &dict->bins[bin_number];

//Is the key already in use?
    for (U32 i=0; i<old_bin_size; i++) {
        if (bin->entries[i].hash == hash && 0 == strcmp(bin->entries[i].key, key)) {

                bin->entries[i].value = value;
                if (entry_handle == NULL) return bbFull;
            //return handle of dictionary entry
                bbHandle new_handle;
                new_handle.vec2u.x = bin_number;
                new_handle.vec2u.y = i;
                *entry_handle = new_handle;
                return bbFull;

        }
    }

    //find an empty slot
    for (U32 i = 0; i < old_bin_size; i++)
    {
        if (bin->entries[i].hash == 0) {
            bin->entries[i].hash = hash;
            bin->entries[i].value = value;
            bbStr_duplicate(&bin->entries[i].key, key);

            if (entry_handle == NULL) return bbSuccess;
            //return handle of dictionary entry
            bbHandle new_handle;
            new_handle.vec2u.x = bin_number;
            new_handle.vec2u.y = i;
            *entry_handle = new_handle;
            return bbSuccess;
        }
    }
//no slot found
    bbDictionary_increase_bin_size(dict, bin_number);


    bin->entries[old_bin_size].hash = hash;
    bin->entries[old_bin_size].value = value;
    bbStr_duplicate(&bin->entries[old_bin_size].key, key);

    if (entry_handle == NULL) return bbSuccess;
    //return handle of dictionary entry
    bbHandle new_handle;
    new_handle.vec2u.x = bin_number;
    new_handle.vec2u.y = old_bin_size;
    *entry_handle = new_handle;
    return bbSuccess;

}

bbFlag bbDictionary_lookup(bbDictionary* dict, const char* key, bbHandle* value, bbHandle* entry_handle) {
    U32 hash = hash_function(key);
    U32 bin_number = hash % dict->num_bins;
    U32 old_bin_size = dict->bins[bin_number].size;
    bbDictionary_bin* bin = &dict->bins[bin_number];
    //bbDebug("key = %s\n", key);

    for (U32 i=0; i<old_bin_size; i++) {
        //bbDebug("key = %s\n", bin->entries[i].key);
        if (bin->entries[i].hash == hash && 0 == strcmp(bin->entries[i].key, key)) {

                *value = bin->entries[i].value;
                if (entry_handle == NULL) return bbSuccess;
                bbHandle new_handle;
                new_handle.vec2u.x = bin_number;
                new_handle.vec2u.y = i;
                *entry_handle = new_handle;
                return bbSuccess;

        }
    }
    return bbEmpty;
}

bbFlag bbDictionary_removeKey(bbDictionary* dict, const char* key) {
    U32 hash = hash_function(key);
    U32 bin_number = hash % dict->num_bins;
    U32 old_bin_size = dict->bins[bin_number].size;
    bbDictionary_bin* bin = &dict->bins[bin_number];
    for (U32 i=0; i<old_bin_size; i++) {
        if (bin->entries[i].hash == hash && 0 == strcmp(bin->entries[i].key, key)) {

            bin->entries[i].value = (bbHandle){0};
            bin->entries[i].hash = 0;
            free(bin->entries[i].key);
            bin->entries[i].key = NULL;
            return bbSuccess;

        }
    }
    return bbEmpty;
}

bbFlag bbDictionary_removeHandle(bbDictionary* dict, bbHandle entry_handle) {
    U32 bin_number = entry_handle.vec2u.x;
    U32 bin_index = entry_handle.vec2u.y;

    bbAssert(bin_number < dict->num_bins, "index out of bounds\n");

    bbDictionary_bin* bin = &dict->bins[bin_number];
    bbAssert(bin_index < bin->size, "index out of bounds\n");

    bbDictionary_entry * entry = &bin->entries[bin_index];

    entry->hash = 0;
    entry->value = (bbHandle){0};
    entry->key[0] = 0;
    return bbSuccess;
}


bbFlag bbDictionary_getKeyN(bbDictionary* dict, bbHandle entry_handle, char* key, U32 buffer_capacity) {
    bbAssert(dict != NULL && key != NULL,"Passing null argument\n");
    U32 bin_number = entry_handle.vec2u.x;
    U32 bin_index = entry_handle.vec2u.y;

    bbAssert(bin_number < dict->num_bins, "index out of bounds\n");

    bbDictionary_bin* bin = &dict->bins[bin_number];
    bbAssert(bin_index < bin->size, "index out of bounds\n");

    bbDictionary_entry * entry = &bin->entries[bin_index];

    return bbStr_setStr(key, entry->key, buffer_capacity);

}

/// get key from entry_handle by allocating a new string
/// caller is responsible for freeing key
bbFlag bbDictionary_duplicateKey(bbDictionary* dict, bbHandle entry_handle, char** key) {
    bbAssert(dict != NULL && key != NULL,"Passing null argument\n");
    U32 bin_number = entry_handle.vec2u.x;
    U32 bin_index = entry_handle.vec2u.y;

    bbAssert(bin_number < dict->num_bins, "index out of bounds\n");

    bbDictionary_bin* bin = &dict->bins[bin_number];
    bbAssert(bin_index < bin->size, "index out of bounds\n");

    bbDictionary_entry * entry = &bin->entries[bin_index];

    bbFlag flag = bbStr_duplicate(key, entry->key);
    bbAssert(flag == bbSuccess, "bbStr_duplicate() malloc failed\n");

    return bbSuccess;
}
