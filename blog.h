#ifndef BLOG_H
#define BLOG_H

//sturcture to represent blog post
struct BlogPost{
	int id;
	char title[200];
	char author[100];
	char date[20];
	char content[5000];
};

//function for create new blog post
int create_blog_post(int id, char *title, char *author, char *content);


//function for reading a blog post

int read_blog_post(int id, struct BlogPost *post);


//function to count total post
int count_blog_post();


//function to generate blog list html
void generate_blog_list_html(char *html);


//function to generate single post html
int generate_blog_post_html(int id, char *html);

#endif
