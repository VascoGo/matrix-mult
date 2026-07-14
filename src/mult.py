import time

sizes = range(1024, 3584, 512)

def OnMult(m_ar, m_br):

    pha = [0] * (m_ar ** 2)

    for i in range(m_ar):
        for j in range(m_ar):
            pha[i * m_ar + j] = 1.0

    phb = [0] * (m_br ** 2)

    for i in range(m_br):
        for j in range(m_br):
            phb[i * m_br + j] = i + 1

    phc = [0] * (m_ar ** 2)

    start = time.perf_counter()

    for i in range(m_ar):
        for j in range(m_br):
            temp = 0
            for k in range(m_ar):
                temp += pha[i * m_ar + k] * phb[k*m_br + j]
            
            phc[i*m_ar + j] = temp

    end = time.perf_counter()

    print(f"Time: {end - start} seconds")

    print("Result matrix: ")

    for i in range(1):
        line_str = ""

        for j in range(min(10, m_br)):
            line_str += str(phc[j]) + " "
        print(line_str)

def OnMultLine(m_ar, m_br):
    pha = [0] * (m_ar ** 2)

    for i in range(m_ar):
        for j in range(m_ar):
            pha[i * m_ar + j] = 1.0

    phb = [0] * (m_br ** 2)

    for i in range(m_br):
        for j in range(m_br):
            phb[i * m_br + j] = i + 1

    phc = [0] * (m_ar ** 2)

    start = time.perf_counter()

    for i in range(m_ar):
        for k in range(m_ar):
            for j in range(m_br):
                phc[i * m_ar + j] += pha[i * m_ar + k] * phb[k * m_br + j]

    end = time.perf_counter()

    print(f"Time: {end - start} seconds")

    print("Result matrix: ")

    for i in range(1):
        line_str = ""

        for j in range(min(10, m_br)):
            line_str += str(phc[j]) + " "
        print(line_str)

selection = "-1"

while selection != "0":

    print("1. Multiplication")
    print("2. Line Multiplication")
    print("3. Block Multiplication")
    print("0. Exit")

    selection = input("Selection?: ")

    if selection == "0":
        break

    #lin = int(input("Dimensions: lins=cols ? "))
    #col = lin

    for size in sizes:

        lin = size
        col = size

        match selection:
            case "1":
                OnMult(lin, col)
            case "2":
                OnMultLine(lin, col)
            case "3":
                print("CASE 3 NOT DEFINED")
            case _:
                print("Invalid Selection")
