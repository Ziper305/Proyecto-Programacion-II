# Genera las entradas de prueba (T01-T10 acumulativas + casos adversos).
import os
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "entradas"))

def reg(i, tipo, desc, zona): return ["1", str(i), str(tipo), desc, str(zona)]

pasos = [
 # T01
 reg(101,1,"Corte de energia en el Coliseo",3) + reg(102,2,"Sin conexion de red en el Estadio",7)
 + reg(103,3,"Proyector danado en Laboratorios",2),
 # T02
 ["2","5","2","5","2","3"],
 # T03
 ["3","103","5"],
 # T04
 ["4"],
 # T05
 ["5"],
 # T06
 ["6","101","6","101"],
 # T07
 ["10","3","5","7","10","3","6","7","5"],
 # T08
 ["10","4","6","7","2","5"],
 # T09
 reg(104,4,"Aire acondicionado sin funcionar",5) + ["7","104","2"],
 # T10
 ["8","999","7","101","5","5","4"],
]
verif = {0:["9","11"],1:["9"],2:["9"],3:["9","11"],4:["8","101","9"],5:["8","101"],
         6:["8","102","9"],7:["8","102"],8:["8","104","9","11"],9:["9","11"]}
for k in range(10):
    entrada = []
    for j in range(k): entrada += pasos[j]
    entrada += ["11"] if k else []          # estado previo
    entrada += pasos[k] + verif[k] + ["0"]
    open(f"T{k+1:02d}.txt","w").write("\n".join(entrada)+"\n")

# T11: BST ascendente vs. orden mezclado
asc = []
for i in range(1,8): asc += reg(i,6,f"Prueba BST ascendente {i}",1)
open("T11a_bst_ascendente.txt","w").write("\n".join(asc+["11","0"])+"\n")
mix = []
for i in [4,2,6,1,3,5,7]: mix += reg(i,6,f"Prueba BST mezclado {i}",1)
open("T11b_bst_mezclado.txt","w").write("\n".join(mix+["11","0"])+"\n")

# T12: empates, cambios repetidos, cancelacion desde heap, pila vacia
t = []
for i in range(201,205): t += reg(i,1,f"Falla electrica numero {i}",i-200)
t += ["2","3"]*4 + ["9"]                    # 4 empates en gravedad 3 -> orden por secuencia
t += ["3","202","5","3","202","1","9"]      # cambios repetidos
t += ["3","202","1"]                        # mismo valor -> rechazo
t += ["7","203","9","11"]                   # cancelar desde heap
t += ["3","204","5","7","204"]              # cambio y luego cancelacion
t += ["4","4","4","4","9","11","0"]         # deshacer: descarta 204, 202 1->5, 202 5->3, pila vacia
open("T12_heap_empates_deshacer.txt","w").write("\n".join(t)+"\n")

# T13: grafo - zona aislada, ruta 0->0, costos invalidos, validaciones de registro
t = ["10","5","0", "10","3","5","7","10","3","6","7","10","5","7","10","1"]
t += reg(301,2,"Antena caida en el Estadio",7) + ["2","4","5","9"]
t += ["10","2","1","2","0","10","2","1","2","-3","10","4","0","0","5","10","4","1","2","3"]
t += reg(302,1,"corto",3) + reg(303,1,"Descripcion valida pero zona base",0)
t += reg(304,1,"Descripcion valida pero zona 8",8) + reg(301,1,"ID repetido para probar",3)
t += reg(-5,1,"ID negativo para probar",3) + reg(305,9,"Tipo fuera de rango",3)
t += reg(306,1,"Gravedad fuera de rango",3) + ["2","9","9","abc","11","0"]
open("T13_grafo_validaciones.txt","w").write("\n".join(t)+"\n")
print("ok")
