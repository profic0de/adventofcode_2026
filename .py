sequence = "abcde"
n = len(sequence)
with open("input.txt", "r") as file:
    codes = file.newlines
codes
def unique(code):
    instr = ""
    for c in code:
        if (c not in instr and c != '?'):
            instr += c
    return instr

def generate(i):
    str = ""
    if (not i):
        str += sequence[0]
    while (i):        
        i -= 1
        str += sequence[i % n]
        i //= n
    return str

for i in range(8):
    print(f"Pattern ({i}):", generate(i))
