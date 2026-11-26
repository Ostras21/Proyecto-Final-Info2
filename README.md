# Jimmy Neutrón y la Noche Más Larga de Colombia

Proyecto final de Informática II (Universidad de Antioquia, 2026-2).

Videojuego 2D hecho en C++ con Qt. Está inspirado en el racionamiento de energía
que vivió Colombia en 1992: Jimmy Neutrón llega por accidente a la Antioquia de esa
época y tiene que ayudar a que vuelva la luz.

## Cómo abrirlo

Abrir `Momento 3/JimmyNeutron.pro` con Qt Creator (Qt 6) y ejecutar.

## Controles

- Flechas o A/D: caminar. Colgado de un gancho sirven para columpiarse.
- Espacio o flecha arriba: saltar, o soltarse del gancho.
- G: momento de genio. Todo va más lento unos segundos y se ve por dónde va a ir el
  salto, pero después a Jimmy le duele la cabeza y camina más despacio.
- R: volver a empezar cuando se gana o se pierde.

## Avance

Ya está armado el primer nivel, el embalse de Guatapé que se está secando. Hay que
recoger las cinco piezas del generador y llevarlas a la casa de máquinas del final
antes de que se acaben los tres minutos. Jimmy tiene tres vidas y pierde una cada vez
que se cae al agua.

- `Entidad`: clase base de todo lo que aparece en el juego.
- `Jimmy`: camina y salta con movimiento parabólico. Cada pieza que carga le suma
  masa y por eso salta menos.
- `Plataforma` y `Balsa`: la balsa hereda de la plataforma y se hunde como un
  oscilador amortiguado cuando Jimmy le cae encima.
- `Gancho`: cuelga de un cable y se mueve como un péndulo. Al soltarse, Jimmy sale
  con la velocidad que llevaba la punta.
- `Pieza`: las partes del generador.
- `Gallinazo`: vigila una zona y se lanza en picada (tiro parabólico) hacia donde
  está Jimmy. Si lo alcanza le tumba la última pieza que recogió.
- `Nivel` y `NivelEmbalse`: el nivel es el dueño de las entidades. El agua va bajando
  con el tiempo y las balsas bajan con ella.

Todavía se dibuja todo con rectángulos, los sprites se ponen más adelante.
