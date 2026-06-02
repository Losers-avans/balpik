import urllib.request
import re
url = 'https://raw.githubusercontent.com/STMicroelectronics/STM32_open_pin_data/master/mcu/STM32F091R(B-C)Tx.xml'
data = urllib.request.urlopen(url).read().decode('utf-8')
for pin in ['PA0', 'PA1']:
    match = re.search(f'<Pin Name="{pin}".*?</Pin>', data, re.DOTALL)
    if match:
        print(match.group(0))
