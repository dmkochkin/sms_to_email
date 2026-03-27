#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "config_init.h"

int config_init(int argc, char **argv, int configNum, char configs[CONFIG_NUM][CONFIG_LENMAX], const char *parameter_name[CONFIG_NUM] ) {

	for (int i = 0; i < CONFIG_NUM; i++) configs[i][0] = 0 ; // wipe all configs values

	char config_file[CONFIG_LENMAX] = CONFIG_FILE  // put default config file

    printf("INFO: config_init. Number of arguments: %d\n", argc);
    size_t strLength;

    for (int i = 0; i < argc; i++) {
        printf("Argument %d: %s\n", i, argv[i]);
	if ( (strcmp(argv[i],"--config") == 0) || (strcmp(argv[i],"-c") == 0) ) { 
		printf("DEBUG:point 1\n");
		i++ ; if (i < argc) {
		  printf("DEBUG:point 2\n");
			strLength = strlen(argv[i]) ; 
			if (strLength >= CONFIG_LENMAX) { printf("ERROR: Length of config file %zd name more then maximum %d \n", strLength, CONFIG_LENMAX -1 ); return -1 ; }
			else strcpy(config_file,argv[i]);
			} else {printf("ERROR:Specified config without value\n"); return -1; }
	}
	else {printf("DEBUG:point 3\n");}
    }
    printf("INFO: use %s as the config_file \n",config_file); 

    char *beginKey;
    char *endKey;
    char *beginVal;
    char *found_symb;
    
    char buffer[BUFFER_SIZE];
    FILE *file_pointer = fopen(config_file, "r");
    if (file_pointer == NULL) perror("WARNING:Error opening file!");
    else { 
	    while (fgets(buffer, sizeof(buffer), file_pointer) != NULL) { 
		    buffer[strlen(buffer) -1] = 0; // cut off \n from line
		    printf("DEBUG:Current line in config file:'%s' ; length id %zd\n", buffer, strlen(buffer));
		    found_symb = NULL ;
		    beginKey = NULL ;
		    endKey = NULL ;
		    beginVal = NULL;

		    found_symb = strchr(buffer, '#'); if (found_symb != NULL) found_symb[0] = 0; // search begin of comment and cut line there
		    strLength = strlen(buffer) ;
		    printf("DEBUG:length of line before comment is %ld \n",strLength );
		    if ( strLength == 0  ) continue ; // lenght of line before comment is zero 
		    for (int i = 0; buffer[i] != '\0'; i++) {
			    if(beginKey == NULL) { if (!isspace((unsigned char)buffer[i])) { beginKey = buffer + i; printf("DEBUG:beginKey i=%d\n",i);} }
			    else if(endKey == NULL) { if( (isspace((unsigned char)buffer[i])) || (buffer[i] == '=') ) {endKey = buffer+i; buffer[i] =0; printf("DEBUG:endKey i=%d\n",i); } }
			    else if(beginVal == NULL) { if( !(isspace((unsigned char)buffer[i])) && (buffer[i] != '=') ) beginVal = buffer+i; }
			    else { if(isspace((unsigned char)buffer[i]) ) { buffer[i] =0; break;  } }
			    }
		    printf("DEBUG:Key is '%s' ;  Value is '%s' \n", beginKey, beginVal);
		    for (int i = 0; i < CONFIG_NUM; i++) if (strcmp(parameter_name[i],beginKey) == 0 ) { strcpy(configs[i],beginVal); break;  } // seach Key and assign Value to configs
		    }

	    fclose(file_pointer);
    }

    char argument_found;
    for (int i = 1; i < argc; i++) { // skip the name of execution file argc[0]
        printf("Argument %d: %s\n", i, argv[i]); 
	argument_found = 0 ;
	if ( argv[i][0] == '-' ) {
	    if ( argv[i][1] == '-' ) {
		printf("DEBUG: Got 2 hypen, long name of config use\n");
		if (strlen(argv[i]) < 4) {printf("WARNING: Argument '%s' in position %d has 2 hyphen and must be long(more then one symbol) but it's not.Ignoring.\n", argv[i] , i  ); continue ; }
		for (int j = 0; j < CONFIG_NUM; j++){
			if (strcmp(argv[i] + 2, parameter_name[j] ) == 0) {
				printf("DEBUG: Argument '%s' is used as config '%s'\n", argv[i]  , parameter_name[j] );
				i++ ; if (i < argc) {
                                strLength = strlen(argv[i]) ;
                                if (strLength >= CONFIG_LENMAX) { printf("ERROR: Length of parameter value %zd name more then maximum %d \n", strLength, CONFIG_LENMAX -1); return -1 ; }
                                else strcpy(configs[j],argv[i]);
                                } else {printf("ERROR:Specified config without value\n"); return -1; }
			}
		}
	    } else {
		printf("DEBUG: Got just 1 hypen, short name (1 symbol) of config use\n");
		if (strlen(argv[i]) > 2) {printf("WARNING: Argument '%s' in position %d has one hyphen and must be short(one symbol) but it's not.Ignoring.\n", argv[i] , i  ); continue ; }
		for (int j = 0; j < CONFIG_NUM; j++){
			if ( argv[i][1] == parameter_name[j][0] ) {
				printf("DEBUG: Argument '%s' is used as config '%s'\n", argv[i]  , parameter_name[j] );
				i++ ; if (i < argc) {
                                strLength = strlen(argv[i]) ;
                                if (strLength >= CONFIG_LENMAX) { printf("ERROR: Length of parameter value %zd name more then maximum %d \n", strLength, CONFIG_LENMAX -1); return -1 ; }
                                else strcpy(configs[j],argv[i]);
                                } else {printf("ERROR:Specified config without value\n"); return -1; }
			}
		}

	    }
	} else printf("WARNING:Expect to get in position %d argument starting from hyphen with parameter name but got '%s'\n", i , argv[i] );
	if (!argument_found) printf("WARNING:Argument '%s' in position %d is unknown(not in list of config). Ignored\n", argv[i] , i );
    }

    printf("INFO: config_init finish. \n");

    return 0;
}
