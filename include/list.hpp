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

    iterator operator++(int){
      iterator temp = m_ptr;
      m_ptr = m_ptr->next;
      return temp;
    }

    iterator operator--(){
      m_ptr = m_ptr->prev;
      return m_ptr;
    }

    iterator operator--(int){
      iterator temp = m_ptr;
      m_ptr = m_ptr->prev;
      return temp;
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

  /**
   * @brief Esse construtor construir uma lista encadeada dupla com nós cabaça e caldo, e com valores do intervalo passado como parametro do construtor
   * 
   * @param first ponteiro para o primeiro elemento do intervalo
   * @param last ponteiro para o elemento após o ultimo 
   */
   template <typename InputIt>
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

  /**
   * @brief faz a lista encadeada recebe os valores da lista passada (Array de valores que esta ao lado direito da igualdade).
   * 
   * @param ilist_ valores passado como argumentos
   * @return list& a propria lista agora com os valores atribbuidos
   */
  list& operator=(std::initializer_list<T> ilist_) { 
  
    //Mesmo motivo da função acima, eu não sei o que esta do lado direito da igualdade, então faço a limpeza para não fica com lixo na memoria.
    clear();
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
  const_iterator begin() const {return const_iterator(m_head->next);}


  /**
   * @brief retorna um iterator para o fim da lista, intervalo aberto;
   * 
   * @return iterator para o ultimo + 1 elemento da lista
   */
  iterator end() { return iterator(m_tail); }
  const_iterator cend() const { return const_iterator(m_tail); }
  const_iterator end() const { return const_iterator(m_tail); }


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
  T front() {  return T{m_head->next->data}; }
  T front() const { return T{m_head->next->data}; }
  T back() {  return T{m_tail->prev->data}; }
  T back() const {  return T{m_tail->prev->data}; }

  /**
   * @brief Adicionar um novo node ao inicio da lista encadeada
   * 
   * @param value_ valor que o novo node recebera 
   */
  void push_front(const T& value_) { 
    Node* nn = new Node(value_);

    nn->next = m_head->next;
    nn->prev = m_head;

    Node* primeiro = m_head->next;

    primeiro->prev = nn;
    m_head->next = nn;

    ++m_len;
  }

  /**
   * @brief Adicionar um elemento ao final da lista encadeada
   * 
   * @param value_ valor que o novo elemento terá
   */
  void push_back(const T& value_) { 
    Node *nn = new Node(value_);

    nn->next = m_tail;
    nn->prev = m_tail->prev;

    Node* ultimo = m_tail->prev;
    ultimo->next = nn;
    m_tail->prev = nn;

    ++m_len;
  }

  /**
   * @brief remover o primeiro elemento da lista encadeada
   * 
   */
  void pop_front() { 
    //Caso trivial, não vou apaga os nó cabeça e nem calda
    if(size() == 0){
      return;
    }
    else{

      Node* todelete = m_head->next;

      m_head->next = todelete->next;
      todelete->next = m_head;

      //
      delete todelete;

      --m_len;
    }
  }

  /**
   * @brief remover o ultimo elemento da lista encadeada
   * 
   */
  void pop_back() { 
  
    if(size() == 0){
      return;
    }
    else{

      Node* todelete = m_tail->prev;

      m_tail->prev = todelete->prev;
      todelete->prev->next = m_tail;

      delete todelete;

      --m_len;
    }
  }

  //=== [IV-a] MODIFIERS W/ ITERATORS
  /**
   * @brief esse metodo faz a substituição dos valores da lista encadeada para os valores do intervalo passado como parametro
   * 
   * @param first_ ponteiro para o primeiro elemento do intervalo
   * @param last_ ponteiro para o elemento após o ultimo
   */
  template <class InItr>
  void assign(InItr first_, InItr last_) { 
    
    //Faça a distruição dos nós que a lista tem;
    clear();

    auto runner = first_;

    while(runner != last_)
    {
      Node* nn = new Node(*runner);

      Node* ultimo = m_tail->prev;

      ultimo->next = nn;

      nn->prev = ultimo;

      nn->next = m_tail;

      m_tail->prev = nn;

      ++runner;
    }

    m_len = std::distance(first_, last_);
   }

  /**
   * @brief esse metodo faz a substituição dos valores da lista encadeada para os valores passados na forma de lista 
   * 
   * @param ilist_ lista de valores
   */
  void assign(std::initializer_list<T> ilist_) { 
    assign(ilist_.begin(), ilist_.end());
  }

  /**
   * @brief função auxiliar para retorna o nó anterior ao iterator
   * 
   */
   template<typename posicao>
  [[nodiscard]]Node* before_idx(posicao pos){

    Node* runner = m_head->next;
    while (runner != m_tail and posicao(runner) != pos) {
        runner = runner->next;
    }
    return runner;
  }

  /**
   * @brief inserir um novo elemento antes do iterator passado
   * 
   * @param pos_ iterator passado como parametro do metodo
   * @param value_ valor que o nó vai receber
   * @return iterator um iterator apontado para o novo elemento inserido
   */
  iterator insert(iterator pos_, const T& value_) { 
  
    Node* nn = new Node(value_);
    
    Node* temp = before_idx(pos_);

    nn->next = temp;
    nn->prev = temp->prev;

    temp->prev->next = nn;
    temp->prev = nn;

    ++m_len;

  return iterator(nn);
 }

 iterator insert(const_iterator pos_, const T& value_) { 
  
    Node* nn = new Node(value_);
    
    Node* temp = before_idx(pos_);

    nn->next = temp;
    nn->prev = temp->prev;

    temp->prev->next = nn;
    temp->prev = nn;

    ++m_len;

  return iterator(nn);
 }

 /**
  * @brief Inserir um intervalo de elementos antes do iterator pos_
  * 
  * @param pos_ posição de inseração do intervalo
  * @param first_ ponteiro para o primeiro elemento do intervalo passado como parametro
  * @param last_ ponteiro para a posição após o ultimo elemento do intervalo passado (intervalo fechado aberto)
  * @return iterator o iterator para o ultimo elemento inserido
  */
  template <typename InItr, typename iteratorgenelico>
  iterator insert(iteratorgenelico pos_, InItr first_, InItr last_) {

    InItr runner = first_;

    Node* retorno;

    while(runner != last_){

      Node* nn = new Node(*runner);
      
      retorno = nn;

      Node* temp = before_idx(pos_);

      nn->next = temp;
      nn->prev = temp->prev;

      temp->prev->next = nn;
      temp->prev = nn;

      ++runner;
    }

    m_len += std::distance(first_, last_);

    return iterator(retorno);
  }
  /**
   * @brief Esse metodo inserir os elementos da lista passada na lista encadeada, na posição antes do cpos_ passado como parametro da função
   * 
   * @param cpos_ posição onde os elementos seram inseridos
   * @param ilist_ lista com elementos para a inserção
   * @return iterator para o ultimo nó inserido na inserção
   */
  iterator insert(iterator cpos_, std::initializer_list<T> ilist_) { 
  
    iterator retorno = insert(cpos_, ilist_.begin(), ilist_.end());

    return iterator(retorno); 
  }
  /**
   * @brief Remover o nó da lista encadeada passado como iterator
   * 
   * @param it_ iterator apontado para o nó que deve ser removido
   * @return iterator para o elemento que esta na posição do it_, depois da remoção
   */
  iterator erase(iterator it_) {

    Node* todelete = before_idx(it_);

    Node* tempanterior = todelete->prev;
    Node* tempfrente = todelete->next;
    
    tempanterior->next = tempfrente;
    tempfrente->prev = tempanterior;

    delete todelete;

    --m_len;

    return iterator(tempfrente); 
  }

  iterator erase(const_iterator it_) {

    Node* todelete = before_idx(it_);

    Node* tempanterior = todelete->prev;
    Node* tempfrente = todelete->next;
    
    tempanterior->next = tempfrente;
    tempfrente->prev = tempanterior;

    delete todelete;

    --m_len;

    return iterator(tempfrente); 
  }

  /**
   * @brief Remover um interalor de valores da lista duplamente encadeada
   * 
   * @param start inicio da remoção
   * @param end aṕos o fim da remoção
   * @return iterator apontado para o elemento da frente do ultimo excluido
   */
  iterator erase(iterator start, iterator end) { 
    
    auto runner = start;

    while(runner != end){

      Node* todelete = before_idx(runner);

      Node* tempanterior = todelete->prev;
      Node* tempfrente = todelete->next;
      
      tempanterior->next = tempfrente;
      tempfrente->prev = tempanterior;

      delete todelete;

      --m_len;
      ++runner;
    }

    return iterator(end);
   }

  //=== [V] UTILITY METHODS

  /**
   * @brief Esse metodo pega duas listas duplamente encadeadas ordenadas, e devolte um lista encadeada com os elementos das duas listas
   * 
   * @param other listas encadeada que foi passada como parametro
   */
  void merge(list& other) {

    Node* Inicio = m_head->next;      
    Node* SeInicio = other.m_head->next; 
    
    while (SeInicio != other.m_tail) {
        if (Inicio == m_tail || SeInicio->data < Inicio->data) {
            
            Node* next_other = SeInicio->next;
            
            SeInicio->prev->next = SeInicio->next;
            SeInicio->next->prev = SeInicio->prev;
            
            SeInicio->prev = Inicio->prev;
            SeInicio->next = Inicio;
            Inicio->prev->next = SeInicio;
            Inicio->prev = SeInicio;
            
            SeInicio = next_other;
        } else {
            Inicio = Inicio->next;
        }
    }
    
    m_len += other.m_len;
    other.clear();

  }

  /**
   * @brief Esse metodo inserir uma lista encadeada em outra lista encadeada na posição passada do cons_iterator
   * 
   * @param pos posição onde o elemento vai ser inserido
   * @param other lista encadeada que vai ser inserida
   */
  void splice(const_iterator pos, list& other) {

    if(other.size() == 0)
    {
      return;
    }

    insert(pos, other.begin(), other.end());
    other.clear();
  }

  /**
   * @brief Esse metodo inverte uma lista encadeada
   * 
   */
  void reverse() {

    Node* current = m_head;
    
    while (current != nullptr) {
        Node* temp = current->next;
        current->next = current->prev;
        current->prev = temp;
        current = temp;
    }
    
    Node* temp_head = m_head;
    m_head = m_tail;
    m_tail = temp_head;

  }

  /**
   * @brief Esse metodo remover os elementos que são duplicados em sequencia.
   * 
   */
  void unique() {
    if (size() <= 1)
    {
      return;
    } 
    
    iterator it = begin();
    iterator next_it = it;
    ++next_it;
    
    while (next_it != end()) {
        if (*it == *next_it) {
            erase(next_it);
            next_it = it;  
            ++next_it;     

        } else {
            ++it;
            ++next_it;
        }

    }
  }

  void Restribuicao() {
    
    Node* current = m_head->next;
    Node* prev = m_head;  
    
    while (current != m_tail) {
        current->prev = prev;  
        prev = current;        
        current = current->next; 
    }
    
    
    m_tail->prev = prev;
    prev->next = m_tail;
}
  /**
   * @brief Faça a ordenação da lista encedeada utilizando o merge sort
   * 
   */
  void sort() {
  
    //Base
    if (m_len <= 1) return;
    
    m_head->next = merge_sort(m_head->next);
    
    // Reconstroi todos os ponteiros 'prev' que foram quebrados durante o merge sort
    Restribuicao();
  }
  Node* merge_sort(Node* start) {
    
    if (start == m_tail || start->next == m_tail) {
        return start; 
    }
    
    Node* slow = start;  
    Node* fast = start;  
    
    while (fast->next != m_tail && fast->next->next != m_tail) {
        slow = slow->next;       
        fast = fast->next->next; 
    }
    
    
    Node* mid = slow->next;  
    slow->next = m_tail;     
    
    Node* esquerda = merge_sort(start);   
    Node* direita = merge_sort(mid);    
    
    Node dummy;           
    Node* tail = &dummy;  
    dummy.next = m_tail;  
    
    while (esquerda != m_tail && direita != m_tail) {
        
        if (direita->data < esquerda->data) {
            tail->next = direita;  
            direita = direita->next; 
        } else {
            tail->next = esquerda;   
            esquerda = esquerda->next;   
        }
        tail = tail->next; 
    }
    
    tail->next = (esquerda != m_tail) ? esquerda : direita;
    
    return dummy.next;
  }
};

//=== [VI] OPETARORS

/**
 * @brief verificar se duas listas encadeadas são iguais
 * 
 * @return true se as listas forem iguais
 * @return false se as listas tiverem ao menos um elemento diferente
 */
template <typename T>
inline bool operator==(const sc::list<T>& l1_, const sc::list<T>& l2_) {

  if(l1_.size() != l2_.size())
  {
    return false;
  }

  auto iniciol1 = l1_.cbegin();
  auto iniciol2 = l2_.cbegin();

  while(iniciol1 != l1_.cend()){

    if( not (*iniciol1 == *iniciol2)){
      return false;
    }
    ++iniciol1;
    ++iniciol2;
  }

  return true;
}

/**
 * @brief verificar se duas listas encadeadas são diferentes
 * 
 * @return true se caso as listas forem diferentes
 * @return false se caso as listas diferente ao menos um elemento igual
 */
template <typename T>
inline bool operator!=(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  
  if(l1_.size() != l2_.size()){
    return true;
  }

  auto iniciol1 = l1_.cbegin();
  auto iniciol2 = l2_.cbegin();

  while(iniciol1 != l1_.cend()){

    if(*iniciol1 != *iniciol2){
      return true;
    }
    ++iniciol1;
    ++iniciol2;
  }

  return false;

}
}  // namespace sc
#endif
