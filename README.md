# Jimmy Neutrón y la Noche Más Larga de Colombia

Proyecto final de Informática II (Universidad de Antioquia, 2026-2).

Videojuego 2D hecho en C++ con Qt. Está inspirado en el racionamiento de energía
que vivió Colombia en 1992: Jimmy Neutrón llega por accidente a la Antioquia de esa
época y tiene que ayudar a que vuelva la luz.

## Cómo abrirlo

Para jugar sin instalar nada: descargar la carpeta `Ejecutable` completa y abrir
`JimmyNeutron.exe` (Windows de 64 bits). La carpeta tiene que ir entera porque ahí
están las librerías de Qt.

Para ver el código: abrir `Momento 3/JimmyNeutron.pro` con Qt Creator (Qt 6) y ejecutar.

## Controles

Nivel 1, el embalse:

- Flechas o A/D: caminar. Colgado de un gancho sirven para columpiarse.
- Espacio o flecha arriba: saltar, o soltarse del gancho.

Nivel 2, Medellín a oscuras:

- Flechas o WASD: mover la patineta. Tiene inercia, no frena de una.
- Quedarse al lado de un transformador para irlo cargando.

Al abrir el juego sale la pantalla de bienvenida. Con espacio se empieza.

En los dos niveles:

- G: momento de genio. Todo va más lento unos segundos y después a Jimmy le duele
  la cabeza. En el embalse muestra por dónde va a ir el salto y en la ciudad sirve
  para aturdir a los ladrones al tocarlos.
- Enter: pasar al siguiente nivel cuando se gana.
- R: volver a empezar el nivel cuando se gana o se pierde.
- N: saltar directo a la ciudad sin terminar el embalse.

Antes de entrar a la ciudad sale una pantalla para escoger la dificultad con las
teclas 1, 2 o 3 (fácil, normal, difícil). Si se pierde en la ciudad, con Enter se
vuelve a esa pantalla para probar con otra.

## Avance

Ya están los dos niveles con sus gráficos.

**Nivel 1, el embalse.** Hay que recoger las cinco piezas del generador y llevarlas a
la casa de máquinas antes de que se acaben los tres minutos. Jimmy tiene tres vidas y
pierde una cada vez que se cae al agua.

**Nivel 2, Medellín a oscuras.** Se ve desde arriba y solo se alcanza a ver lo que
alumbra la linterna. Hay que cargar los cuatro transformadores antes de que amanezca.
Los ladrones de cable roban batería y no dejan cargar si están cerca. En algún
momento de la noche llega la hora Gaviria y el reloj se adelanta.

Clases:

- `Entidad`: clase base de todo lo que aparece en el juego. Las piezas del generador
  son entidades tal cual, porque solo tienen que estar quietas.
- `Jimmy`: en el embalse camina y salta con movimiento parabólico, y cada pieza que
  carga le suma masa. En la ciudad va en patineta con inercia y fricción.
- `Plataforma`: el piso donde se para Jimmy. Puede ser fija o una balsa, que se hunde
  como un oscilador amortiguado cuando Jimmy le cae encima.
- `Gancho`: cuelga de un cable y se mueve como un péndulo.
- `Gallinazo`: vigila una zona y se lanza en picada hacia donde está Jimmy.
- `Transformador`: se carga como un capacitor en un circuito RC mientras Jimmy está
  cerca, y se descarga si lo dejan a medias.
- `Ladron`: hace su ronda por las calles y persigue a Jimmy si lo ve.
- `Goddard`: el perro robot de Jimmy. Es el agente inteligente del juego, nadie lo
  maneja. En cada vuelta hace cuatro cosas: percibe lo que hay alrededor, razona qué
  le conviene hacer, actúa y aprende de cómo le fue.
- `Nivel`, `NivelEmbalse` y `NivelCiudad`: cada nivel es el dueño de sus entidades.
- `Juego`: lleva en qué nivel va la partida, la dificultad y el puntaje.
- `VistaJuego`: la ventana, el teclado, el dibujo y el sonido.
- `Sprite`: el dibujo animado de cada entidad. Recorta el cuadro que toca de una hoja
  de imágenes que tiene una animación por fila.
- `Marcador`: el tablero de arriba con el reloj, las vidas, las piezas, la batería y
  la barra del genio. Se pinta a mano con `QPainter`.

Goddard puede seguir a Jimmy, alertar cuando viene un ladrón (lo deja ver en la
oscuridad), adelantarse a alumbrar el camino al transformador o atravesársele al
ladrón para distraerlo. A cada acción le lleva un peso que sube o baja según el
resultado (`w = w + alfa * (r - w)`) y además recuerda en qué zonas han robado a
Jimmy. Todo eso lo guarda en `memoria_goddard.txt` al terminar la partida, así que
la próxima vez arranca con lo que ya aprendió. En el marcador se ve qué está haciendo
y cuatro barritas con los pesos.

La dificultad está en `PerfilDificultad`. No cambia solo números: en difícil el ladrón
más cercano va a dañar el transformador que se está cargando, la patineta resbala más
y los transformadores se descargan más rápido.

Las imágenes están en `Momento 3/sprites` y entran al programa por `recursos.qrc`,
así quedan metidas dentro del ejecutable.
