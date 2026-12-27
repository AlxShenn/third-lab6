#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Строит чёрно-белую блок-схему определения алгебраической структуры (SVG)."""

FS = 15          # размер шрифта
LH = 19          # межстрочный интервал
FONT = "DejaVu Sans, Arial, Helvetica, sans-serif"

CW, CH = 1100, 1150

out = []
add = out.append

# ---------------------------------------------------------------- фигуры
def _text(cx, cy, lines, weight="normal", size=FS):
    n = len(lines)
    first = cy - (n - 1) * LH / 2 + size * 0.36
    for i, ln in enumerate(lines):
        add(
            f'<text x="{cx}" y="{first + i * LH:.1f}" font-family="{FONT}" '
            f'font-size="{size}" font-weight="{weight}" text-anchor="middle" '
            f'fill="#000">{ln}</text>'
        )


def rect(cx, cy, w, h, lines, terminal=False):
    sw = 2.4 if terminal else 1.5
    add(
        f'<rect x="{cx - w / 2}" y="{cy - h / 2}" width="{w}" height="{h}" '
        f'rx="14" ry="14" fill="#fff" stroke="#000" stroke-width="{sw}"/>'
    )
    _text(cx, cy, lines, weight="bold" if terminal else "normal")


def diamond(cx, cy, hw, hh, lines):
    pts = f"{cx},{cy - hh} {cx + hw},{cy} {cx},{cy + hh} {cx - hw},{cy}"
    add(f'<polygon points="{pts}" fill="#fff" stroke="#000" stroke-width="1.5"/>')
    _text(cx, cy, lines)


def poly(points, arrow=True, dashed=False):
    d = " ".join(f"{x},{y}" for x, y in points)
    dash = ' stroke-dasharray="6 4"' if dashed else ""
    me = ' marker-end="url(#a)"' if arrow else ""
    add(
        f'<polyline points="{d}" fill="none" stroke="#000" stroke-width="1.5"'
        f'{dash}{me} stroke-linejoin="miter"/>'
    )


def label(x, y, txt, anchor="middle", size=13):
    add(
        f'<text x="{x}" y="{y}" font-family="{FONT}" font-size="{size}" '
        f'text-anchor="{anchor}" fill="#000">{txt}</text>'
    )


# ---------------------------------------------------------------- каркас
add(
    f'<svg xmlns="http://www.w3.org/2000/svg" width="{CW}" height="{CH}" '
    f'viewBox="0 0 {CW} {CH}">'
)
add('<defs><marker id="a" viewBox="0 0 10 10" refX="9.5" refY="5" '
    'markerWidth="7" markerHeight="7" orient="auto-start-reverse">'
    '<path d="M0,0 L10,5 L0,10 z" fill="#000"/></marker></defs>')
add(f'<rect width="{CW}" height="{CH}" fill="#fff"/>')

# заголовок
add(
    f'<text x="{CW / 2}" y="42" font-family="{FONT}" font-size="22" '
    f'font-weight="bold" text-anchor="middle" fill="#000">'
    f'Определение алгебраической структуры</text>'
)

# ---------------------------------------------------------------- узлы
A = (500, 104, 264, 66)            # Задано множество и операции
B = (500, 258, 132, 50)            # Есть одна операция? (ромб)
C = (240, 440, 176, 88)            # ассоциативность/нейтральный/обратный (ромб)
F = (790, 430, 172, 76)            # сложение — абелева группа? (ромб)
H = (790, 600, 148, 54)            # есть дистрибутивность? (ромб)
J = (790, 900, 186, 90)            # каждый ненулевой обратим? (ромб)

# результаты
GROUPA = (110, 620, 152, 56)
NOGROUPA = (320, 620, 156, 56)
NOKOL = (455, 800, 260, 76)
RING = (790, 740, 152, 56)
FIELD = (620, 1055, 148, 56)
RINGNOT = (952, 1055, 196, 56)

# ---------------------------------------------------------------- связи
# A -> B
poly([(500, A[1] + A[3] / 2), (500, B[1] - B[3] - 6)])

# B: ветвление Да / Нет (две операции)
trunk = 330
poly([(500, B[1] + B[3]), (500, trunk)], arrow=False)
poly([(240, trunk), (500, trunk)], arrow=False)
poly([(790, trunk), (500, trunk)], arrow=False)
poly([(240, trunk), (240, C[1] - C[3] - 6)])
poly([(790, trunk), (790, F[1] - F[3] - 6)])
label(310, trunk - 10, "Да")
label(700, trunk - 10, "Нет — две операции")

# C: Да -> Группа, Нет -> Не группа
trunk2 = 548
poly([(240, C[1] + C[3]), (240, trunk2)], arrow=False)
poly([(110, trunk2), (240, trunk2)], arrow=False)
poly([(320, trunk2), (240, trunk2)], arrow=False)
poly([(110, trunk2), (110, 620 - 28 - 6)])
poly([(320, trunk2), (320, 620 - 28 - 6)])
label(172, trunk2 - 10, "Да")
label(282, trunk2 - 10, "Нет")

# F: Да -> H ; Нет -> «Не кольцо»
poly([(790, F[1] + F[3]), (790, H[1] - H[3] - 6)])
label(804, F[1] + F[3] + 26, "Да", anchor="start")
poly([(790 - F[2], F[1]), (440, F[1]), (440, 800 - 38 - 6)])
label(560, F[1] - 12, "Нет")

# H: Да -> Кольцо ; Нет -> «Не кольцо»
poly([(790, H[1] + H[3]), (790, 740 - 28 - 6)])
label(804, H[1] + H[3] + 26, "Да", anchor="start")
poly([(790 - H[2], H[1]), (500, H[1]), (500, 800 - 38 - 6)])
label(596, H[1] - 12, "Нет")

# Кольцо -> J
poly([(790, 740 + 28), (790, J[1] - J[3] - 6)])

# J: Да -> Поле ; Нет -> Кольцо, но не поле
trunk3 = 1005
poly([(790, J[1] + J[3]), (790, trunk3)], arrow=False)
poly([(620, trunk3), (790, trunk3)], arrow=False)
poly([(952, trunk3), (790, trunk3)], arrow=False)
poly([(620, trunk3), (620, 1055 - 28 - 6)])
poly([(952, trunk3), (952, 1055 - 28 - 6)])
label(700, trunk3 - 10, "Да")
label(876, trunk3 - 10, "Нет")

# ---------------------------------------------------------------- вывод
rect(*A, ["Задано множество и операции"])
diamond(*B, ["Есть одна операция?"])
diamond(*C, ["Ассоциативность,", "нейтральный и обратный", "для каждого?"])
diamond(*F, ["Сложение образует", "абелеву группу?"])
diamond(*H, ["Есть дистрибутивность?"])
diamond(*J, ["Каждый ненулевой элемент", "обратим по умножению?"])
rect(*GROUPA, ["Группа"], terminal=True)
rect(*NOGROUPA, ["Не группа"], terminal=True)
rect(*NOKOL, ["Не кольцо по данному", "определению"], terminal=True)
rect(*RING, ["Кольцо"], terminal=True)
rect(*FIELD, ["Поле"], terminal=True)
rect(*RINGNOT, ["Кольцо, но не поле"], terminal=True)

add("</svg>")

with open("algebra-structure-flowchart.svg", "w", encoding="utf-8") as f:
    f.write("\n".join(out) + "\n")
print("ok", CW, CH)
