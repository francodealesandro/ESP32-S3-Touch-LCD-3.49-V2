#pragma once
// regalo-donato: todo lo que se edita para personalizar el regalo, en un solo archivo (UTF-8).
// Cambiar un mensaje o la fecha de cumpleaños no toca nada más. Solo nombres de pila: nada de datos personales.

#define DONATO_NOMBRE "DONATO"
#define DONATO_NAC_ANIO 2006
#define DONATO_NAC_MES 12
#define DONATO_NAC_DIA 10

// Mensajes de la familia (rotan cada DONATO_MSG_MS; un toque pasa al siguiente). Cada uno: quién, texto.
// Se pueden usar tildes y ñ (en las fuentes retro se dibujan con un puntito arriba).
struct DonatoMsg {
  const char *quien, *texto;
};
static const DonatoMsg DONATO_MENSAJES[] = {
  { "ROSELLA", "¡Feliz cumple, hermano! Que el nivel 20 venga con todos los logros." },
  { "MAMÁ", "¡Feliz cumple, Donato! Te queremos mucho." },
  { "PAPÁ", "¡Feliz cumple! A seguir sumando XP." },
  { "KEVIN", "¡Feliz cumple, primo! Partida nueva, nivel 20." },
  { "FRANCO", "Este aparatito es tuyo: cambialo, rompelo, y si algo sale mal, volvé a la base." },
  { "JULIETA", "¡Feliz cumple, Dona! Que sea un año épico." },
  { "MELINA", "¡Feliz cumple! Que tengas un gran año." },
  { "DANIEL", "¡Feliz cumple! 100% de sincronización este año." },
  { "NATY", "¡Feliz cumple, primo! Te quiero mucho." },
  { "LA FAMILIA", "20 años. Nada es verdad, todo está permitido... menos olvidarse de festejar." },
};
#define DONATO_MSG_COUNT (int)(sizeof(DONATO_MENSAJES) / sizeof(DONATO_MENSAJES[0]))
#define DONATO_MSG_MS 8000UL
