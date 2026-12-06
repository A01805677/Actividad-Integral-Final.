# Actividad Integral 5 - Actividad Integral sobre el uso de códigos hash

Recordemos que un DDoS es un tipo de ataque en el que un actor malicioso busca interrumpir el funcionamiento de un servicio o nodo de red, inundándolo con peticiones superfluas con la intención de sobrecargar sus sistemas/recursos. Si las peticiones superfluas se originan de fuentes diversas (distintos nodos en diversas redes) se dice que el ataque está distribuido. En esta última actividad integral intentaremos determinar si nuestra red fue usada en un DDoS, así como su objetivo.

En equipos, hacer una aplicación que:

1. Lea el archivo de entrada correspondiente al equipo, resultante de la Actividad Integral 1 (bitácora ordenada por fecha y hora).
2. Cuente el número de "accesos cercanos" para cada una de los dominios que aparecen como destino en la bitácora.
   1. Definiremos un “acceso cercano” como dos conexiones realizadas al mismo dominio/ip destino en una ventana de 30 segundos (la IPs de origen no necesariamente serán las mismas).
   2. Utilizar un mapa (`unordered_map`) para almacenar dominio destino, último acceso y contador de accesos cercanos:
      1. `unordered_map<string, pair<time_t, int>>`
      2. **Llave:** Dominio destino (`string`)
      3. **Valor:** Par (`pair`) de acceso más reciente (`time_t`) y contador (`int`)
         1. Para el acceso más reciente pueden usar el tipo de dato que encuentren más práctico, no necesariamente tiene que ser `time_t`.
   3. Leer bitácora, por cada línea
      1. Identificar fecha-hora como acceso actual
      2. Identificar dominio destino
      3. Revisa si el dominio ya existe en el mapa
         1. Utiliza la función `count` para revisar si la llave ya existe
      4. Si dominio destino no existe en mapa
         1. Agregar dominio como llave con acceso actual y contador = 0 como valor
      5. Si dominio ya existe en mapa
         1. Comparar acceso actual con acceso más reciente
            1. Pueden usar la función `difftime(time_t end, time_t begining)` para calcular la diferencia en segundos entre dos fechas.
         2. Si la diferencia es menor o igual a 30 segundos, sumar 1 a contador
         3. Actualizar acceso más reciente a acceso actual
