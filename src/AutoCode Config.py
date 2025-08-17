#-*-coding:utf-8-*-
import os.path
import sys
import tkinter as tk
from multiprocessing.connection import answer_challenge
from tkinter import ttk

__version__ = '0.1.0'
__author__ = 'NanoCode38'.lower()

class Main:
    def __init__(self) -> None:
        with open('config.dat') as fb:
            speed = fb.read().split(' ')
            word_space = int(speed[1])
            line_space = int(speed[2])
            speed:int | list[str] = int(float(speed[0]) * 1000)
        self.root = tk.Tk()
        self.root.title("Configuration")
        self.root.geometry("320x500")
        self.root.resizable(False, False)
        ttk.Label(self.root, text="* To change the main program output text, \nmodify the input.txt file in the current directory *").pack(side='top')
        ttk.Label(self.root, text="Typing speed(Word/ms):").place(x=1, y=40)
        ttk.Label(self.root, text="Word space(Char):").place(x=1, y=65)
        ttk.Label(self.root, text="Line space(Char):").place(x=1, y=90)
        # Add a Spinbox for typing speed
        self.speed = tk.IntVar(value=speed)  # Default value for speed
        self.word_space = tk.IntVar(value=word_space)
        self.line_space = tk.IntVar(value=line_space)
        tk.Spinbox(self.root, from_=1, to=5000, textvariable=self.speed, wrap=True).place(x=140, y=40)
        tk.Spinbox(self.root, from_=0, to=500, textvariable=self.word_space, wrap=True).place(x=140, y=65)
        tk.Spinbox(self.root, from_=0, to=500, textvariable=self.line_space, wrap=True).place(x=140, y=90)

        ttk.Button(self.root, text="Confirm", command=self.save).place(x=10, y=470)
        ttk.Button(self.root, text="Apply", command=self.exit_and_save).place(x=120, y=470)
        ttk.Button(self.root, text="Quit", command=self.exit).place(x=230, y=470)

    def run(self) -> None:
        self.root.mainloop()

    def save(self) -> None:
        with open('config.dat', 'w') as fb:
            fb.write(str(float(self.speed.get()) / 1000) + ' ')
            fb.write(str(self.word_space.get()) + ' ')
            fb.write(str(self.line_space.get()))

    def exit_and_save(self) -> None:
        self.save()
        self.exit()

    def exit(self) -> None:
        self.root.destroy()
        self.root.quit()
        sys.exit(0)


if __name__ == '__main__':
    if not os.path.isfile('config.dat'):
        os.chdir("..")
    Main().run()
