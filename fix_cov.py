with open('interface.cpp', 'r', encoding='utf-8') as f:
    t = f.read()
# remove coverage case line
start = t.find('case 6: item->setText(QString(\'%1%\')')
if start != -1:
    # find next break and closing brace
    end = t.find('\n}', start)
    if end != -1:
        t = t[:start] + t[end+1:]
    else:
        t = t[:start]
with open('interface.cpp', 'w', encoding='utf-8', newline='') as f:
    f.write(t)
print('coverage case removed')
