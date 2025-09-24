#pragma once
#include "books.h";
#include "tbb/concurrent_vector.h"
#include <gumbo.h>

using namespace std;

class Extractor {
public:
    static string GetAttr(GumboNode* node, const std::string& name) {
        if (node->type != GUMBO_NODE_ELEMENT) return "";
        //searches for an attribute of name name
        GumboAttribute* attr = gumbo_get_attribute(&node->v.element.attributes, name.c_str());
        return attr ? attr->value : ""; //if found returns its value, otherwise returns ""
    }

    static string GetText(GumboNode* node) {
        if (node->type == GUMBO_NODE_TEXT) {
            return node->v.text.text;
        }
        return "";
    }
    //parse all books, extract DOM from html
    static void ParseBooksFromHtml(const std::string& html, Books& books) {
        GumboOutput* output = gumbo_parse(html.c_str());
        Traverse(output->root, books);
        gumbo_destroy_output(&kGumboDefaultOptions, output);
    }

  
    //passes books by reference, so it works as ittended
    static void Traverse(GumboNode* node, Books& books) {
        if (node->type != GUMBO_NODE_ELEMENT) return;

        //Look for <article class="product_pod">, as it signifies a book
        if (node->v.element.tag == GUMBO_TAG_ARTICLE) {
            //gets value of attribue named class of the given node
            std::string cls = GetAttr(node, "class");
            if (cls == "product_pod") {
                books.books.push_back(ParseBookStatic(node));
            }
        }

        GumboVector* children = &node->v.element.children;
        for (unsigned int i = 0; i < children->length; i++) {
            Traverse(static_cast<GumboNode*>(children->data[i]), books);
        }
    }

    static Book ParseBook(GumboNode* article) {
        Book b;

        if (article->type != GUMBO_NODE_ELEMENT) return b; //shouldnt occur, will return empty books

        GumboVector* children = &article->v.element.children;
        for (unsigned int i = 0; i < children->length; i++) {
            GumboNode* child = static_cast<GumboNode*>(children->data[i]);
            ExtractTitle(child, b);
            ExtractPrice(child, b);
            ExtractRating(child, b);
        }

        return b;
    }

    //wrong as fitst the tag is h3, and then insidie it is tag_A for which the lower func would work
    static void ExtractTitle(GumboNode* node, Book& book) {
        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_A) {
            std::string title = GetAttr(node, "title"); //gets value of attribute title
            if (!title.empty()) {
                book.title = title;
            }
        }
    }

    static void ExtractPrice(GumboNode* node, Book& book) {
        cout << "price first check" << endl;

        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_DIV) {
            cout << "price SECOND CHECK check" << endl;
            std::string cls = GetAttr(node, "class");
            cout << "cls is: " << cls << endl;

            if (cls == "product_price") {
                cout << "price THIRD CHECK check" << endl;

                //assume first child is <p class="price_color">
                GumboNode* price_p = static_cast<GumboNode*>(node->v.element.children.data[0]);
                for (unsigned int i = 0; i < price_p->v.element.children.length; i++) {
                    GumboNode* child = static_cast<GumboNode*>(price_p->v.element.children.data[i]);
                    if (child->type == GUMBO_NODE_TEXT) {
                        cout << "price is: " << child->v.text.text << endl;
                        book.setPrice(child->v.text.text);
                        break;
                    }
                }
            }
        }
    }

    static void ExtractRating(GumboNode* node, Book& book) {
        if (node->type == GUMBO_NODE_ELEMENT && node->v.element.tag == GUMBO_TAG_P) {
            std::string cls = GetAttr(node, "class"); //get value of cls
            //make sure it contains star-raing which implies it is the star rating
            if (cls.find("star-rating") != std::string::npos) {
                //Example: "star-rating Three"
                //since its after the only ' ' i find the location of ' '
                size_t pos = cls.rfind(' ');
                //if it is indeed present
                if (pos != std::string::npos) {
                    //take the word that follows after it whole, as thats the number i need
                    book.setStars(cls.substr(pos + 1));
                }
            }
        }
    }


    static Book ParseBookStatic(GumboNode* article) {
        Book b;

        if (!article || article->type != GUMBO_NODE_ELEMENT) return b;

        //children of <article>
        GumboVector* articleChildren = &article->v.element.children;

        //--- Rating ---
        //<p class="star-rating One"> is the 2nd significant child (after image_container div)
        GumboNode* ratingP = static_cast<GumboNode*>(articleChildren->data[3]);
        if (ratingP && ratingP->type == GUMBO_NODE_ELEMENT) {
            std::string cls = GetAttr(ratingP, "class");
            size_t pos = cls.find_last_of(' ');
            if (pos != std::string::npos)
                b.setStars(cls.substr(pos + 1));
        }

        //--- Title ---
        //<h3><a title="...">Title</a></h3> is the child of <article>
        GumboNode* h3Node = static_cast<GumboNode*>(articleChildren->data[5]);
        if (h3Node && h3Node->type == GUMBO_NODE_ELEMENT && h3Node->v.element.children.length > 0) {
            GumboNode* aNode = static_cast<GumboNode*>(h3Node->v.element.children.data[0]);
            if (aNode && aNode->type == GUMBO_NODE_ELEMENT) {
                b.title = GetAttr(aNode, "title");
            }
        }

        //price
        GumboNode* productPriceDiv = static_cast<GumboNode*>(articleChildren->data[7]);
        if (productPriceDiv && productPriceDiv->type == GUMBO_NODE_ELEMENT) {
            GumboVector* priceDivChildren = &productPriceDiv->v.element.children;
            for (unsigned int i = 0; i < priceDivChildren->length; i++) {
                GumboNode* child = static_cast<GumboNode*>(priceDivChildren->data[i]);
                if (child && child->type == GUMBO_NODE_ELEMENT && child->v.element.tag == GUMBO_TAG_P) {
                    std::string cls = GetAttr(child, "class");
                    if (cls == "price_color" && child->v.element.children.length > 0) {
                        //cout << "FOUND PRICE COLOR" << endl;
                        GumboNode* textNode = static_cast<GumboNode*>(child->v.element.children.data[0]);
                        if (textNode && textNode->type == GUMBO_NODE_TEXT) {
                            //cout << "FOUND THE PRICE ITSELF!!!" << textNode->v.text.text << endl;
                            b.setPrice(textNode->v.text.text);
                            break; //stop after finding price
                        }
                    }
                }
            }
        }

        return b;
    }


};

//sad mozda se eventualno vratim na dinamicko i popravim
//jedan din. radi, title ne bi trebalo da bude tesko popraviti
//problem je treci, price


//sem toga sad moram paralelizovati ovo ekstraktovanje
//i onda dodati adekvatne paralellizacju u books itd. 