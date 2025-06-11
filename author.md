# Identificação Pessoal

- Nome: *Haniel Lucas Machado Rocha*
- Email: *hani.lucas70@gmail.com*
- Nome: *Theo Henrique da Silva Borges*
- Email: *theo123b@gmail.com*
- Turma: *Turma 02*

# Descrição do Projeto
Esse projeto tem a finalidade de aprimorar os conhecimentos dos alunos sobre a classe vector, além de praticar boas práticas ao fazer classes em c++. O projeto consiste na implementação de uma classe sc::vector, com as mesmas funcionalidades do std::vector. No trabalho, foram submetidos testes dos atributos e métodos presentes na classe std::vector, para que a nova classe implementada tivesse as mesmas características da tradicional do c++.

# O que foi feito:
Aqui listamos o que foi feito por cada discente.

### Por Haniel Lucas Machado Rocha:
```
Funções do vector: Erase, Erase_Range, insert_initializer, ref_front, ref_back, const_back, const front
Funções do iterator: begin, cbegin, end, cend, pre_inc, post_inc, pre_dec
Comentários Doxygen
```

### Por Theo Henrique da Silva Borges:
```
Funções do vector: default_constructor, size_constructor, range_constructor, copy_constructor, assignment operator, assignment initializer, size, clear, push_back, pop_back, assign_count_values, const_index_op, ref_index_op, const_at_index, ref_at_index, reserve, capacity, shrink, equal operator, different operator, insert, insert range.
Funções do Iterator: difference, dereference, add offset iterator, add iterator offset, sub iterator offset, self add it offset, self sub iterator offset, less, equal, leq, geq, equal, different.
```

# Dificuldades

Em certos momentos, era difícil alocar memória corretamente. Em nenhum momento foi um grande impeditivo para a realização do projeto, mas é algo que tomou muito tempo: Desenhando os espaços de memória para simular alocações.
Além disso, havia erro nos testes do insert_range e push_back. O insert_range alocava memória erroneamente, mas como pensamos que o problema estava no vector implementado, ficamos um tempo tentando resolver. De forma análoga, o push_back apresentava Warnings de tipagem causados pelos testes.
Ademais, a parte mais difícil foi pensar em como implementar as funções mais difíceis, como insert e erase. 

# Indique quais métodos das classes abaixo foram implementados
Abaixo estão listadas todos os métodos que foram implementados.
## Implementação do Vector

**Special members (21 credits)**
- [V] Regular constructor (3 credits)
- [V] Destructor (3 credits)
- [V] Copy constructor (3 credits)
- [V] Constructor from range (3 credits)
- [V] Constructor from initialize list (3 credits)
- [V] Assignment operator (x 2) (6 credits)

**Iterator methods (4 credits)**
- [V] `begin()` (1 credits)
- [V] `end()` (1 credits)
- [V] `cbegin()` (1 credits)
- [V] `cend()` (1 credits)

**Capacity methods (3 credits)**
- [V] `empty()` (1 credits);
- [V] `size()` (1 credits);
- [V] `capacity()` (1 credits);

**Modifiers methods (52 credits)**
- [V] `clear()` (1 credits)
- [V] `push_back()` (3 credits)
- [V] `pop_back()` (3 credits)
- [V] `insert()` \times 6 (18 credits)
- [V] `reserve()` (3 credits)
- [V] `shrink_to_fit()` (3 credits)
- [V] `assign()` \times 3 (9 credits)
- [V] `erase()` \times 4 (12 credits)

**Element access methods (10 credits)**
- [V] `front()` (1 credits)
- [V] `back()` (1 credits)
- [V] `operator[]()` \times 2 (4 credits)
- [V] `at()` \times 2 (4 credits)

**Operators (2 credits)**
- [V] `operator==()` (1 credits)
- [V] `operator!=()` (1 credits)

## Implementação do Iterator

**Special members (3 credits)**
- [V] Regular constructor (1 credits)
- [V] Copy constructor (1 credits)
- [V] Assignment operator (1 credits)

**Navigation methods (17 credits)**
- [V] increment operator `++it` and `it++` (2 credits)
- [V] decrement operator `--it` and `it--` (2 credits)
- [V] forward jump operator `it + n` or `n + it`   (2 credits)
- [V] backward jump operator `it - n`  (1 credits)
- [V] forward self jump operator `it += n`  ($2$ credits);
- [V] backward self jump operator `it -= n`   ($2$ credits);
- [V] difference between iterators `it1-it2` (1 credits)
- [V] dereference operator `*it` (1 credits)
- [V] equality/difference operators `it1==it2` and `it1!=it2` (2 credits)
- [V] greater/less than operators `it1<it2` and `it1>it2` ($2$ credits);
--------
&copy; DIMAp/UFRN 2021.