import sys
from pathlib import Path

SYMBOLS = set("{}()[].,;+-*/&|<>=~")
KEYWORDS = {
    "class", "constructor", "function", "method", "field", "static", "var",
    "int", "char", "boolean", "void", "true", "false", "null", "this",
    "let", "do", "if", "else", "while", "return"
}

token_list = []
token_index = 0
current_class_name = ""
label_counter = 0
sym_table_cls = {}
sym_table_sub = {}
count_stat = 0
count_field = 0
count_arg = 0
count_var = 0
vm_out_file = None

def sym_table_start_sub():
    global sym_table_sub, count_arg, count_var
    sym_table_sub.clear()
    count_arg = 0
    count_var = 0

def sym_table_define(n, t, k):
    global sym_table_cls, sym_table_sub, count_stat, count_field, count_arg, count_var
    
    if k == "static":
        sym_table_cls[n] = {'type': t, 'kind': k, 'idx': count_stat}
        count_stat += 1
    elif k == "field":
        sym_table_cls[n] = {'type': t, 'kind': k, 'idx': count_field}
        count_field += 1
    elif k == "arg":
        sym_table_sub[n] = {'type': t, 'kind': k, 'idx': count_arg}
        count_arg += 1
    elif k == "var":
        sym_table_sub[n] = {'type': t, 'kind': k, 'idx': count_var}
        count_var += 1

def sym_table_has(n):
    return n in sym_table_sub or n in sym_table_cls

def sym_table_get(n):
    return sym_table_sub.get(n, sym_table_cls.get(n))

def sym_table_count(k):
    if k == "field":
        return count_field
    if k == "var":
        return count_var
    return 0

def seg(k):
    if k == "static":
        return "static"
    if k == "field":
        return "this"
    if k == "arg":
        return "argument"
    if k == "var":
        return "local"
    return ""

def isSymbol(c):
    return c in SYMBOLS

def isKeyword(s):
    return s in KEYWORDS

def tokenize(path):
    with open(path, 'r') as f:
        s = f.read()

    raw = []
    t = ""
    str_lit = False
    blk = False
    i = 0
    n = len(s)

    while i < n:
        if not blk and i + 1 < n and s[i:i+2] == '/*':
            blk = True
            i += 2
            continue
        if blk and i + 1 < n and s[i:i+2] == '*/':
            blk = False
            i += 2
            continue
        if blk:
            i += 1
            continue

        if not blk and i + 1 < n and s[i:i+2] == '//':
            while i < n and s[i] != '\n':
                i += 1
            continue

        c = s[i]

        if str_lit:
            t += c
            if c == '"':
                raw.append(t)
                t = ""
                str_lit = False
            i += 1
        elif c.isspace():
            if t:
                raw.append(t)
                t = ""
            i += 1
        elif isSymbol(c):
            if t:
                raw.append(t)
                t = ""
            raw.append(c)
            i += 1
        elif c == '"':
            if t:
                raw.append(t)
                t = ""
            t = '"'
            str_lit = True
            i += 1
        else:
            t += c
            i += 1
            
    if t:
        raw.append(t)

    tok = []
    for x in raw:
        if isKeyword(x):
            tok.append({'type': "keyword", 'val': x})
        elif x and isSymbol(x[0]):
            tok.append({'type': "symbol", 'val': x})
        elif x and x.isdigit():
            tok.append({'type': "int", 'val': x})
        elif x and x[0] == '"':
            tok.append({'type': "string", 'val': x[1:-1]})
        else:
            tok.append({'type': "ident", 'val': x})
    
    return tok

def vm_init(f):
    global vm_out_file
    vm_out_file = open(f, 'w')

def vm_fdef(n, l):
    vm_out_file.write(f"function {n} {l}\n")

def vm_push(s, i):
    vm_out_file.write(f"push {s} {i}\n")

def vm_pop(s, i):
    vm_out_file.write(f"pop {s} {i}\n")

def vm_op(c):
    vm_out_file.write(f"{c}\n")

def vm_call(n, a):
    vm_out_file.write(f"call {n} {a}\n")

def vm_ret():
    vm_out_file.write("return\n")

def vm_label(l):
    vm_out_file.write(f"label {l}\n")

def vm_go(l):
    vm_out_file.write(f"goto {l}\n")

def vm_ifgo(l):
    vm_out_file.write(f"if-goto {l}\n")

def vm_close():
    vm_out_file.close()

def cur():
    return token_list[token_index]

def adv():
    global token_index
    tk = token_list[token_index]
    token_index += 1
    return tk

def eq(s):
    return cur()['val'] == s

def need(s):
    global token_index
    token_index += 1

def type():
    c = token_list[token_index]
    return c['type'] == "ident" or (c['type'] == "keyword" and c['val'] in {"int", "char", "boolean"})

def class_():
    global current_class_name
    need("class")
    current_class_name = adv()['val']
    need("{")
    while eq("static") or eq("field"):
        classVar()
    while eq("constructor") or eq("function") or eq("method"):
        subr()
    need("}")

def classVar():
    k = adv()['val']
    ty = adv()['val']
    n = adv()['val']
    sym_table_define(n, ty, k)
    while eq(","):
        adv()
        n2 = adv()['val']
        sym_table_define(n2, ty, k)
    need(";")

def subr():
    sk = adv()['val']
    if eq("void") or type():
        adv()
    name = adv()['val']
    sym_table_start_sub()
    if sk == "method":
        sym_table_define("this", current_class_name, "arg")
    need("(")
    params()
    need(")")
    need("{")
    while eq("var"):
        varDec()
    
    vm_fdef(f"{current_class_name}.{name}", sym_table_count("var"))
    
    if sk == "constructor":
        vm_push("constant", sym_table_count("field"))
        vm_call("Memory.alloc", 1)
        vm_pop("pointer", 0)
    elif sk == "method":
        vm_push("argument", 0)
        vm_pop("pointer", 0)
        
    stats()
    need("}")

def params():
    if type():
        ty = adv()['val']
        n = adv()['val']
        sym_table_define(n, ty, "arg")
        while eq(","):
            adv()
            ty2 = adv()['val']
            n2 = adv()['val']
            sym_table_define(n2, ty2, "arg")

def varDec():
    need("var")
    ty = adv()['val']
    n = adv()['val']
    sym_table_define(n, ty, "var")
    while eq(","):
        adv()
        n2 = adv()['val']
        sym_table_define(n2, ty, "var")
    need(";")

def stats():
    while True:
        if eq("let"):
            let_()
        elif eq("if"):
            if_()
        elif eq("while"):
            while_()
        elif eq("do"):
            do_()
        elif eq("return"):
            ret_()
        else:
            break

def do_():
    need("do")
    subCall()
    need(";")
    vm_pop("temp", 0)

def let_():
    need("let")
    name = adv()['val']
    is_array = False
    if eq("["):
        adv()
        expr()
        need("]")
        s = sym_table_get(name)
        vm_push(seg(s['kind']), s['idx'])
        vm_op("add")
        is_array = True
    
    need("=")
    expr()
    need(";")
    
    if is_array:
        vm_pop("temp", 0)
        vm_pop("pointer", 1)
        vm_push("temp", 0)
        vm_pop("that", 0)
    else:
        s = sym_table_get(name)
        vm_pop(seg(s['kind']), s['idx'])

def while_():
    global label_counter
    need("while")
    a, b = label_counter, label_counter + 1
    label_counter += 2
    vm_label(f"WHILE_EXP{a}")
    need("(")
    expr()
    need(")")
    vm_op("not")
    vm_ifgo(f"WHILE_END{b}")
    need("{")
    stats()
    need("}")
    vm_go(f"WHILE_EXP{a}")
    vm_label(f"WHILE_END{b}")

def if_():
    global label_counter
    need("if")
    need("(")
    expr()
    need(")")
    f, e = label_counter, label_counter + 1
    label_counter += 2
    vm_op("not")
    vm_ifgo(f"IF_FALSE{f}")
    need("{")
    stats()
    need("}")
    if eq("else"):
        vm_go(f"IF_END{e}")
        vm_label(f"IF_FALSE{f}")
        adv()
        need("{")
        stats()
        need("}")
        vm_label(f"IF_END{e}")
    else:
        vm_label(f"IF_FALSE{f}")

def ret_():
    need("return")
    if not eq(";"):
        expr()
    else:
        vm_push("constant", 0)
    need(";")
    vm_ret()

def exprList():
    n = 0
    if not eq(")"):
        expr()
        n = 1
        while eq(","):
            adv()
            expr()
            n += 1
    return n

def subCall():
    n = adv()['val']
    nargs = 0
    if eq("."):
        adv()
        sub = adv()['val']
        need("(")
        if sym_table_has(n):
            s = sym_table_get(n)
            vm_push(seg(s['kind']), s['idx'])
            nargs = 1 + exprList()
            need(")")
            vm_call(f"{s['type']}.{sub}", nargs)
        else:
            nargs = exprList()
            need(")")
            vm_call(f"{n}.{sub}", nargs)
    else:
        need("(")
        vm_push("pointer", 0)
        nargs = 1 + exprList()
        need(")")
        vm_call(f"{current_class_name}.{n}", nargs)

def expr():
    term()
    while cur()['val'] in {"+", "-", "*", "/", "&", "|", "<", ">", "="}:
        op = adv()['val']
        term()
        if op == "+": vm_op("add")
        elif op == "-": vm_op("sub")
        elif op == "*": vm_call("Math.multiply", 2)
        elif op == "/": vm_call("Math.divide", 2)
        elif op == "&": vm_op("and")
        elif op == "|": vm_op("or")
        elif op == "<": vm_op("lt")
        elif op == ">": vm_op("gt")
        elif op == "=": vm_op("eq")

def term():
    global token_index
    x = cur()

    if x['type'] == "int":
        adv()
        vm_push("constant", int(x['val']))
        return

    if x['type'] == "string":
        adv()
        vm_push("constant", len(x['val']))
        vm_call("String.new", 1)
        for c in x['val']:
            vm_push("constant", ord(c))
            vm_call("String.appendChar", 2)
        return

    if x['type'] == "keyword":
        adv()
        if x['val'] == "true":
            vm_push("constant", 1)
            vm_op("neg")
        elif x['val'] == "false" or x['val'] == "null":
            vm_push("constant", 0)
        elif x['val'] == "this":
            vm_push("pointer", 0)
        return

    if x['val'] == "(":
        adv()
        expr()
        need(")")
        return

    if x['val'] == "-" or x['val'] == "~":
        adv()
        term()
        vm_op("neg" if x['val'] == "-" else "not")
        return

    if x['type'] == "ident":
        name = adv()['val']
        if eq("["):
            adv()
            expr()
            need("]")
            s = sym_table_get(name)
            vm_push(seg(s['kind']), s['idx'])
            vm_op("add")
            vm_pop("pointer", 1)
            vm_push("that", 0)
            return
        
        if eq("(") or eq("."):
            token_index -= 1
            subCall()
            return

        if sym_table_has(name):
            s = sym_table_get(name)
            vm_push(seg(s['kind']), s['idx'])
        return

in_path = Path(sys.argv[1])
files = []

if in_path.is_dir():
    files = list(in_path.glob("*.jack"))
elif in_path.suffix == ".jack":
    files.append(in_path)

for f in files:
    token_list = tokenize(str(f))
    token_index = 0
    current_class_name = ""
    label_counter = 0
    
    sym_table_cls = {}
    sym_table_sub = {}
    count_stat = 0
    count_field = 0
    count_arg = 0
    count_var = 0
    
    vm_out_file = None
    
    vm_path = f.with_suffix(".vm")
    vm_init(str(vm_path))
    class_()
    
    vm_close()