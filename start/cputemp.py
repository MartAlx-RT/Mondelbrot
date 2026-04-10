import psutil

temps = psutil.sensors_temperatures()
max_temp = 0;

print('sensor,label,temperature °C')
for sensor, entries in temps.items():
    for entry in entries:
        if(entry.current > max_temp):
            max_temp = entry.current
        if(entry.label):
            print(f'{sensor},{entry.label},{entry.current}');
        else:
            print(f'{sensor},-,{entry.current}');

print(f'maxtemp,{max_temp}')

