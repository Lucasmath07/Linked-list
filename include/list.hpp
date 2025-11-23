#ifndef LIST_HPP
#define LIST_HPP

#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>

namespace sc {
template <typename T>
class list {
private:
  //=== the data node.
  struct Node {
    T data;
    Node* prev;
    Node* next;

    Node(T d = T(), Node* n = nullptr, Node* p = nullptr){
      data = d;
      next = n;
      prev = p;
    } 

  };

public:
  class const_iterator {
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    Node* m_ptr;

    const_iterator(Node* ptr = nullptr) : m_ptr(ptr) {};

    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;

    const_iterator& operator++() {  
        m_ptr = m_ptr->next;        
        return *this;
    }

    const_iterator operator++(int) {  
        const_iterator temp = *this;
        m_ptr = m_ptr->next;        
        return temp;
    }

    
    const_reference operator*() const { 
        return m_ptr->data;
    }

    
    bool operator!=(const const_iterator& esquerda) const { 
        return m_ptr != esquerda.m_ptr;
    }

    bool operator==(const const_iterator& esquerda) const {
        return m_ptr == esquerda.m_ptr;
    }

    
    const_iterator& operator--() {
        m_ptr = m_ptr->prev;
        return *this;
    }

    const_iterator operator--(int) {
        const_iterator temp = *this;
        m_ptr = m_ptr->prev;
        return temp;
    }
  };

  class iterator {
    //=== Some aliases to help writing a clearer code.
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    //atributo do iterator.
    Node* m_ptr;

    iterator(Node* ptr = nullptr) : m_ptr(ptr) {}
    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;

    iterator operator++(){
      m_ptr = m_ptr->next;
      return m_ptr;
    }

    iterator operator--(){
      m_ptr = m_ptr->prev;
      return m_ptr;
    }

    reference operator*(){
      return m_ptr->data;
    }

    bool operator!=(const iterator & direita){
      return m_ptr != direita.m_ptr;
    }
    
    bool operator==(const iterator & direita){
      return m_ptr == direita.m_ptr;
    }

  };

  //=== Private members.
private:
  size_t m_len;  // comprimento da lista.
  Node* m_head;  // nó cabeça.
  Node* m_tail;  // nó calda.

public:

  //=== Public interface

  //=== [I] Special members
  /**
   * @brief Construtor de lista encadeada dupla com nó caldo e nó cabeça (Esse construtor vazio).
   * 
   */
  list() {
    /*  Head & tail nodes.
     *     +---+    +---+
     *     |   |--->|   |--+
     *     | H |    | T |  |
     *  +--|   |<---|   |  |
     *  |  +---+    +---+  |
     *  |                  |
     * ===                ===
     *  =                  =
     */
     //Crios os nós 
     m_head = new Node;
     m_tail = new Node;

     //Faço a atribuição do next do head (Cabeça )para ser o tail(Calda), e depois faço o prev do tail ser o head.
     m_head->next = m_tail;
     m_tail->prev = m_head;

     //Faço a atribuição dos ponteiros nulos ao nós cabeça e caldo
     m_head->prev = nullptr;
     m_tail->next = nullptr;

     m_len = 0;
  }

  /**
   * @brief Esse construtor construir uma lista encadeada dupla com nós cabeças e caldos, com valores padrão do tipo de dado passado para cria a lista encadeada
   * 
   * @param count quantidade de nós que a lista encadeada tera na inicialização
   */
  explicit list(size_t count) { 
    
     m_head = new Node;
     m_tail = new Node;

     //Faço a atribuição do next do head (Cabeça )para ser o tail(Calda), e depois faço o prev do tail ser o head.
     m_head->next = m_tail;
     m_tail->prev = m_head;

     //Faço a atribuição dos ponteiros nulos ao nós cabeça e caldo
     m_head->prev = nullptr;
     m_tail->next = nullptr;

    
     for(size_t i = 0; count > i; ++i){

      //Crio o nó, e faço a atribuição do valor padrão
      Node *nn = new Node(T());

      //Faça a inicialização, posso criar um construtor padrão para isso depois...
      //nn->data = T();
      //nn->next = nullptr;
      //nn->prev = nullptr;
      
      //Nó temporavel apenas para manipulação
      //Na primeira interação do i = 0, o prev da caldo seria o nó cabeça
      Node *ultimovalido = m_tail->prev;
      
      //O ultimo nó (valido) receberia como next o nó que foi criado
      //valido: nó que não são cabeça e nem caldo
      ultimovalido->next = nn;
      
      nn->prev = ultimovalido;
      
      //O next do novo nó sera apontado para o nó cabeça
      nn->next = m_tail;
      
      //Aqui faço a atualização do nó calda recebe novo nó inserido
      m_tail->prev = nn;
      
     }

     //Atualizo o total de itens na lista
     m_len = count;
   }

  template <typename InputIt>


  /**
   * @brief Esse construtor construir uma lista encadeada dupla com nós cabaça e caldo, e com valores do intervalo passado como parametro do construtor
   * 
   * @param first ponteiro para o primeiro elemento do intervalo
   * @param last ponteiro para o elemento após o ultimo 
   */
  list(InputIt first, InputIt last) { 
    
    m_head = new Node;
    m_tail = new Node;

    //Faço a atribuição do next do head (Cabeça )para ser o tail(Calda), e depois faço o prev do tail ser o head.
    m_head->next = m_tail;
    m_tail->prev = m_head;

    //Faço a atribuição dos ponteiros nulos ao nós cabeça e caldo
    m_head->prev = nullptr;
    m_tail->next = nullptr;

    auto runner = first;

    while(runner != last){
    Node *nn = new Node(*runner);

    Node *ultimovalido = m_tail->prev;
    
    ultimovalido->next = nn;
    
    nn->prev = ultimovalido;
    
    nn->next = m_tail;
    
    m_tail->prev = nn;
    
    ++runner;
    }

    m_len = std::distance(first, last);

   }

  list(const list& clone_) { 
    
    m_head = new Node;
    m_tail = new Node;

    //Faço a atribuição do next do head (Cabeça )para ser o tail(Calda), e depois faço o prev do tail ser o head.
    m_head->next = m_tail;
    m_tail->prev = m_head;

    //Faço a atribuição dos ponteiros nulos ao nós cabeça e caldo
    m_head->prev = nullptr;
    m_tail->next = nullptr;

    auto runner = clone_.m_head->next;

    while(runner != clone_.m_tail){
      Node *nn = new Node(runner->data);

      Node *ultimovalido = m_tail->prev;
      
      ultimovalido->next = nn;
      
      nn->prev = ultimovalido;
      
      nn->next = m_tail;
      
      m_tail->prev = nn;
      
      runner = runner->next;
     }

    m_len = clone_.m_len;
    
   }

  /**
   * @brief Construtor que iniciar uma lista duplamente encadeada com valores passado dentro dos parametros
   * 
   * @param ilist_ lista/array com valores que seram colocandos como valores da lista encadeada
   */
  list(std::initializer_list<T> ilist_) {
     
     m_head = new Node;
     m_tail = new Node;

     //Faço a atribuição do next do head (Cabeça )para ser o tail(Calda), e depois faço o prev do tail ser o head.
     m_head->next = m_tail;
     m_tail->prev = m_head;

     //Faço a atribuição dos ponteiros nulos ao nós cabeça e caldo
     m_head->prev = nullptr;
     m_tail->next = nullptr;

     auto runner = ilist_.begin();

     while(runner != ilist_.end()){
      Node *nn = new Node(*runner);

      Node *ultimovalido = m_tail->prev;
      
      ultimovalido->next = nn;
      
      nn->prev = ultimovalido;
      
      nn->next = m_tail;
      
      m_tail->prev = nn;
      
      ++runner;
     }

     m_len = ilist_.size();
   }

   /**
    * @brief Destrutor da lista encadeada
    * 
    */
  ~list() { 
    clear();
    delete m_tail;
    delete m_head;
   }

   /**
    * @brief a lista encadeada do lado esquerdo do sinal de igualdade recebe os valores da lista encadeada do lado direito
    * 
    * @param rhs lista encadeada passada dentro do construtor
    * @return list& a lista do lado esquerdo da igualdade
    */
  list& operator=(const list& rhs) { 
   
  //Coloquei o clear pois a lista do lado esquerdo pode ser maior que a do lado direito
  //e depois da atribuição as listas encadeadas devem ser iguais
  clear(); 

   auto runner = rhs.m_head->next;

    while(runner != rhs.m_tail){
      Node *nn = new Node(runner->data);

      Node *ultimovalido = m_tail->prev;
      
      ultimovalido->next = nn;
      
      nn->prev = ultimovalido;
      
      nn->next = m_tail;
      
      m_tail->prev = nn;
      
      runner = runner->next;
     }

    m_len = rhs.m_len;

    return *this; 
  }
  list& operator=(std::initializer_list<T> ilist_) { 
  
    //Mesmo motivo da função acima, eu não sei o que esta do lado direito da igualdade, então faço a limpeza para não fica com lixo na memoria.
    clear();
    auto runner = ilist_.begin();

    while(runner != end()){

    }
    
    return *this; 
  }


  //=== [II] ITERATORS
  
  /**
   * @brief retorna um iterator para o inicio da lista
   * 
   * @return iterator 
   */
  iterator begin() { return iterator(m_head->next); }
  const_iterator cbegin() const { return const_iterator(m_head->next); }


  /**
   * @brief retorna um iterator para o fim da lista, intervalo aberto;
   * 
   * @return iterator para o ultimo + 1 elemento da lista
   */
  iterator end() { return iterator(m_tail); }
  const_iterator cend() const { return const_iterator(m_tail); }


  //=== [III] Capacity/Status
  /**
   * @brief Esse metodo retorna um boleando informando se a lista endaceada esta vazio ou não
   * 
   * @return true caso em que a lista esta vazia
   * @return false caso em que a lista não esta vazia
   */
  [[nodiscard]] bool empty() const { return m_len == 0; } // Feito 

  /**
   * @brief Esse retornar a quantiadade de elementos que a lista endaceada possui
   * 
   * @return size_t size_t é o tipo de retorno da função que é um inteiro sem sinal
   */
  [[nodiscard]] size_t size() const { return m_len; } //Feito


  //=== [IV] Modifiers
  /**
   * @brief apago os nós internos da lista duplamente encadeada, e depois faço a associação do nó cabeça e nó calda
   * 
   */
  void clear() { 

    Node* current = m_head->next;
    
    while (current != m_tail) {
        Node* to_delete = current;
        current = current->next;
        delete to_delete;
    }
    
    m_head->next = m_tail;
    m_tail->prev = m_head;
    m_len = 0;  

  }
  T front() { /* TODO */ return T{}; }
  T front() const { /* TODO */ return T{}; }
  T back() { /* TODO */ return T{}; }
  T back() const { /* TODO */ return T{}; }

  void push_front(const T& value_) { /* TODO */ }
  void push_back(const T& value_) { /* TODO */ }
  void pop_front() { /* TODO */ }
  void pop_back() { /* TODO */ }

  //=== [IV-a] MODIFIERS W/ ITERATORS
  template <class InItr>
  void assign(InItr first_, InItr last_) { /* TODO */ }
  void assign(std::initializer_list<T> ilist_) { /* TODO */ }

  iterator insert(iterator pos_, const T& value_) { /* TODO */ return iterator{}; }
  template <typename InItr>
  iterator insert(iterator pos_, InItr first_, InItr last_) { /* TODO */
    return iterator{};
  }
  iterator insert(iterator cpos_, std::initializer_list<T> ilist_) { /* TODO */ return iterator{}; }

  iterator erase(iterator it_) { /* TODO */ return iterator{}; }
  iterator erase(iterator start, iterator end) { /* TODO */ return iterator{}; }

  //=== [V] UTILITY METHODS
  void merge(list& other) {}
  void splice(const_iterator pos, list& other) {}
  void reverse() {}
  void unique() {}
  void sort() {}
};

//=== [VI] OPETARORS
template <typename T>
inline bool operator==(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  /* TODO */ return true;
}

template <typename T>
inline bool operator!=(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  /* TODO */ return true;
}
}  // namespace sc
#endif
