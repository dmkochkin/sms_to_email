
#define CONFIG_NUM 6
#define CONFIG_LENMAX 260
#define CONFIG_FILE "/etc/smsbridge/client.conf"; // default config file. Must be shorter then CONFIG_LENMAX

#define BUFFER_SIZE 500

int config_init(int argc, char **argv, int configNum, char configs[CONFIG_NUM][CONFIG_LENMAX], const char *parameter_name[CONFIG_NUM] );
