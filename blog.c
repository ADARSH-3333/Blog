#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include "blog.h"

#define POSTS_DIR "posts"

int create_blog_post(int id, char *title, char *author, char *content){
	char filename[256];
	sprintf(filename,"posts/%d.txt",id);
	FILE *fp = fopen(filename, "w");
	if(fp == NULL){
		printf("file not found");
		return 0;
	}char date[20];
	time_t now = time(NULL);
	struct tm *t = localtime(&now);
	strftime(date, sizeof(date), "%y-%m-%d",t);

	fprintf(fp, "Title: %s\n", title);
	fprintf(fp, "Author: %s\n", author);
	fprintf(fp, "Date: %s\n", date);
	fprintf(fp, "---\n");
	fprintf(fp,"%s\n\n", content);

	fclose(fp);
	return 1;
}


int read_blog_post(int id , struct BlogPost *post){
	char filename[256];
	sprintf(filename, "posts/%d.txt",id);
	FILE *fp = fopen(filename, "r");
	if(fp==NULL){
		printf("File not found!!!!");
		return 0;
	}post->id = id;
	char line[256];
	fgets(line, sizeof(line), fp);
	strcpy(post->title, line + 7);
	post->title[strcspn(post->title, "\n")] = 0;

//read author line
	fgets(line, sizeof(line), fp);
	strcpy(post->author, line + 8);
	post->author[strcspn(post->author, "\n")] = 0;

	//read date
	fgets(line, sizeof(line), fp);
	strcpy(post->date, line + 5);
	post->date[strcspn(post->date, "\r\n")] = 0;
	//skip separator line
	fgets(line, sizeof(line), fp);


	//reading remaining lines
	post->content[0] = '\0';
	while(fgets(line, sizeof(line), fp)){
		strcat(post->content, line);
	}fclose(fp);
	return 1;
}

int count_blog_posts(){
//open posts directory
	DIR *dir = opendir(POSTS_DIR);
	if(dir == NULL){
		printf("Directory doesn't exist");
	}
	
	//count the .txt files 
	struct dirent *entry;
	int count = 0;
	while((entry= readdir(dir)) != NULL){
		if (strstr(entry->d_name, ".txt") != NULL){
			count++;
		}
	}closedir(dir);
	return count;
}

void generate_blog_list_html(char *html){
	sprintf(html,
			"<html><head><title>Blog Post</title></head><body>"
			"<h1>My Blog Posts</h1>"
			"<a href='/'>Home</a> | <a href='/about'>About</a><hr>"
	       );
	//Get count of posts
	int total = count_blog_posts();

	if(total == 0){
		strcat(html, "<p>No blog posts yet.</p></body></html>");
		return;
	}struct BlogPost post;
	char temp[500];
	for (int i = 1; i <= total; i++){
		if(read_blog_post(i,&post)){
			sprintf(temp,
					"<div style='margin: 20px 0; padding:10px; border:1px solid #ccc;'>"
					"<h2><a href='/blog/%d'>%s</a></h2>"
					"<p><small>By %s on %s</small></p>"
					"</div>",
					post.id, post.title, post.author, post.date
			       );
			strcat(html, temp);
		}
	}

	strcat(html, "</body></html>");


}



int generate_blog_post_html(int id, char *html){
	struct BlogPost post;
	if (!read_blog_post(id,&post)){
		printf("Post not found!!!");
	}sprintf(html,
			"<html><head><title>%s</title></head><body>"
			"<a href='/blog'>Back  to the Blog List</a><hr>"
			"<h1>%s</h1>"
			"<p><small>By %s on %s</small></p><hr>"
			"<div style='white-space: pre-wrap;'>%s</div>"
			"</body><html>",
			post.title, post.title, post.author, post.date, post.content
		);
	return 1;
}
