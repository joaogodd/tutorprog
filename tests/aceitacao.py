"""Validação da jornada completa pelo executável distribuído."""
import os
import subprocess
import unittest
from pathlib import Path


def jogar(entradas):
    processo = subprocess.run([os.environ.get("TUTOR_BIN", "./build/tutor")], input=entradas, text=True,
                              capture_output=True, check=True, timeout=5)
    return processo.stdout


class Jornada(unittest.TestCase):
    def test_a01_primeira_tentativa(self):
        tela = jogar("1\n2\n2\n1\n0\n")
        Path("build/A01.txt").write_text(tela)
        for etapa in range(1, 4):
            self.assertEqual(tela.count(f"Desafio {etapa}/3"), 1)
        self.assertEqual(tela.count("Correto!"), 3)
        self.assertNotIn("Pista:", tela)
        self.assertIn("Acertos na primeira tentativa: 3/3", tela)

    def test_a02_recuperacao(self):
        tela = jogar("1\nx\n1\n2\n2\n1\n0\n")
        Path("build/A02.txt").write_text(tela)
        mensagens = ["Entrada inválida", "Pista: Resolva a multiplicação primeiro.",
                     "Correto!", "Desafio 2/3", "Desafio 3/3",
                     "Acertos na primeira tentativa: 2/3"]
        posicoes = [tela.index(mensagem) for mensagem in mensagens]
        self.assertEqual(posicoes, sorted(posicoes))
        self.assertEqual(tela.count("Desafio 1/3"), 3)

    def test_r01_interrupcao(self):
        self.assertIn("Sessão encerrada.", jogar(""))

    def test_r02_entrada_longa(self):
        tela = jogar("1\n" + "2" * 100 + "\n2\n2\n1\n0\n")
        self.assertEqual(tela.count("Entrada inválida"), 1)
        self.assertIn("Acertos na primeira tentativa: 3/3", tela)

    def test_a03_dois_modulos(self):
        tela = jogar("1\n2\n2\n1\n2\n1\n3\n2\n2\n0\n")
        Path("build/A03.txt").write_text(tela)
        self.assertIn("Módulo: Operadores e expressões", tela)
        self.assertIn("Módulo: Condicionais", tela)
        self.assertEqual(tela.count("Acertos na primeira tentativa: 3/3"), 1)
        self.assertEqual(tela.count("Acertos na primeira tentativa: 2/3"), 1)
        self.assertNotIn("5/3", tela)
        self.assertTrue(tela.rstrip().endswith("Até a próxima!"))

    def test_r03_modulo_inexistente(self):
        tela = jogar("4\nx\n3\n1\n2\n3\n0\n")
        self.assertEqual(tela.count("Módulo inválido"), 2)
        self.assertIn("Módulo: Laços de repetição", tela)
        self.assertIn("Acertos na primeira tentativa: 3/3", tela)

    def test_r04_interrupcao_no_meio_do_modulo(self):
        tela = jogar("2\n3\n")
        self.assertIn("Desafio 2/3", tela)
        self.assertIn("Sessão encerrada.", tela)

    def test_r05_entradas_de_borda(self):
        tela = jogar("1\n12\n2")
        self.assertEqual(tela.count("Entrada inválida"), 1)
        self.assertIn("Correto!", tela)
        self.assertIn("Sessão encerrada.", tela)
        tela = jogar("1\n" + "2" * 100)
        self.assertIn("Entrada inválida", tela)
        self.assertIn("Sessão encerrada.", tela)


if __name__ == "__main__":
    unittest.main(verbosity=2)
